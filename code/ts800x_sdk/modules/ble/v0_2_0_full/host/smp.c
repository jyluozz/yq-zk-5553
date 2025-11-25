#include "host\smp.h"
#include "host\l2cap.h"
#include "host\hci_core.h"
#include "base\bt_common.h"
#include "utils\byteorder.h"
#include "tinycrypt\constants.h"
#include "host\conn.h"
#include "hci\hci_def.h"
#include "crypto\bt_crypto.h"
#include "crypto.h"
#include "utils\sys_work.h"
#include "host\att.h"
#include "bt_log.h"

#if defined (CONFIG_BT_SMP)

/*
#undef LOG_DBG
#undef LOG_ERR
#define LOG_DBG printf
#define LOG_ERR printf
*/

#define SMP_TIMEOUT K_SECONDS(30)

#if defined(CONFIG_BT_SIGNING)
#define SIGN_DIST BT_SMP_DIST_SIGN_KEY
#else
#define SIGN_DIST 0
#endif

#if defined(CONFIG_BT_PRIVACY)
#define ID_DIST BT_SMP_DIST_ID_KEY
#else
#define ID_DIST 0
#endif

#define LINK_DIST 0

#define RECV_KEYS (BT_SMP_DIST_ENC_KEY | BT_SMP_DIST_ID_KEY | SIGN_DIST | LINK_DIST)
#define SEND_KEYS (BT_SMP_DIST_ENC_KEY | ID_DIST | SIGN_DIST | LINK_DIST)

#define RECV_KEYS_SC (RECV_KEYS & ~(BT_SMP_DIST_ENC_KEY))
#define SEND_KEYS_SC (SEND_KEYS & ~(BT_SMP_DIST_ENC_KEY))

#if defined(CONFIG_BT_BONDABLE)
#define BT_SMP_AUTH_BONDING_FLAGS BT_SMP_AUTH_BONDING
#else
#define BT_SMP_AUTH_BONDING_FLAGS 0
#endif /* CONFIG_BT_BONDABLE */

#if defined(CONFIG_BT_FIXED_PASSKEY)
#define DISPLAY_FIXED(smp) (CONFIG_BT_FIXED_PASSKEY && \
			    fixed_passkey != BT_PASSKEY_INVALID && \
			    (smp)->method == PASSKEY_DISPLAY)
#else
#define DISPLAY_FIXED(conn) 0
#endif /* CONFIG_BT_FIXED_PASSKEY */

#if defined(CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
#define BT_SMP_AUTH_DEFAULT (BT_SMP_AUTH_BONDING_FLAGS)
#else
#define BT_SMP_AUTH_DEFAULT (BT_SMP_AUTH_BONDING_FLAGS | BT_SMP_AUTH_SC)
#endif

static bool sc_supported;
static bool oobd_present;
#if defined (CONFIG_BTP_TESTER)
static bool btp_support_mitm = true;
#endif
static const uint8_t *sc_public_key;
#ifdef CONFIG_BT_FIXED_PASSKEY
static unsigned int fixed_passkey = BT_PASSKEY_INVALID;
#endif
extern struct bt_conn_auth_cb *bt_auth;
extern struct bt_conn_auth_info_cb *bt_auth_info;
#if defined (CONFIG_BT_BONDABLE)
static bool bondable = true;
#else
static bool bondable = false;
#endif

#if defined (CONFIG_BTP_TESTER)
void bt_smp_set_mitm(uint8_t flag)
{
    LOG_DBG("SET MITM CONFIG with flag %u", flag);
    btp_support_mitm = (flag != 0);
}
#endif

enum pairing_method {
	JUST_WORKS,			/* JustWorks pairing */
	PASSKEY_INPUT,		/* Passkey Entry input */
	PASSKEY_DISPLAY,	/* Passkey Entry display */
	PASSKEY_CONFIRM,	/* Passkey confirm, Numeric Comparison */
	PASSKEY_ROLE,		/* Passkey Entry depends on role */
	LE_SC_OOB,			/* LESC Out of Band */
	LEGACY_OOB,			/* Legacy Out of Band */
};

#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
/* based on table 2.8 Core Spec 2.3.5.1 Vol. 3 Part H */
static const uint8_t gen_method_legacy[5 /* remote */][5 /* local */] = {
	{ JUST_WORKS, JUST_WORKS, PASSKEY_INPUT, JUST_WORKS, PASSKEY_INPUT },
	{ JUST_WORKS, JUST_WORKS, PASSKEY_INPUT, JUST_WORKS, PASSKEY_INPUT },
	{ PASSKEY_DISPLAY, PASSKEY_DISPLAY, PASSKEY_INPUT, JUST_WORKS, PASSKEY_DISPLAY },
	{ JUST_WORKS, JUST_WORKS, JUST_WORKS, JUST_WORKS, JUST_WORKS },
	{ PASSKEY_DISPLAY, PASSKEY_DISPLAY, PASSKEY_INPUT, JUST_WORKS, PASSKEY_ROLE },
};
#endif /* CONFIG_BT_SMP_SC_PAIR_ONLY */

#if !defined(CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
/* based on table 2.8 Core Spec 2.3.5.1 Vol. 3 Part H */
static const uint8_t gen_method_sc[5 /* remote */][5 /* local */] = {
	{ JUST_WORKS, JUST_WORKS, PASSKEY_INPUT, JUST_WORKS, PASSKEY_INPUT },
	{ JUST_WORKS, PASSKEY_CONFIRM, PASSKEY_INPUT, JUST_WORKS, PASSKEY_CONFIRM },
	{ PASSKEY_DISPLAY, PASSKEY_DISPLAY, PASSKEY_INPUT, JUST_WORKS, PASSKEY_DISPLAY },
	{ JUST_WORKS, JUST_WORKS, JUST_WORKS, JUST_WORKS, JUST_WORKS },
	{ PASSKEY_DISPLAY, PASSKEY_CONFIRM, PASSKEY_INPUT, JUST_WORKS, PASSKEY_CONFIRM },
};
#endif /* !CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY */

enum {
    SMP_FLAG_CFM_DELAYED,	/* if confirm should be send when TK is valid */
	SMP_FLAG_ENC_PENDING,	/* if waiting for an encryption change event */
	SMP_FLAG_KEYS_DISTR,	/* if keys distribution phase is in progress */
	SMP_FLAG_PAIRING,	    /* if pairing is in progress */
	SMP_FLAG_TIMEOUT,	    /* if SMP timeout occurred */
	SMP_FLAG_SC,		    /* if LE Secure Connections is used */
	SMP_FLAG_PKEY_SEND,	    /* if should send Public Key when available */
	SMP_FLAG_DHKEY_PENDING,	/* if waiting for local DHKey */
	SMP_FLAG_DHKEY_GEN,     /* if generating DHKey */
	SMP_FLAG_DHKEY_SEND,	/* if should generate and send DHKey Check */
	SMP_FLAG_USER,		    /* if waiting for user input */
	SMP_FLAG_DISPLAY,       /* if display_passkey() callback was called */
	SMP_FLAG_OOB_PENDING,	/* if waiting for OOB data */
	SMP_FLAG_BOND,		    /* if bonding */
	SMP_FLAG_SC_DEBUG_KEY,	/* if Secure Connection are using debug key */
	SMP_FLAG_SEC_REQ,	    /* if Security Request was sent/received */
	SMP_FLAG_DHCHECK_WAIT,	/* if waiting for remote DHCheck (as periph) */
//	SMP_FLAG_DERIVE_LK,	    /* if Link Key should be derived */
	// SMP_FLAG_BR_CONNECTED,	/* if BR/EDR channel is connected */
	// SMP_FLAG_BR_PAIR,	    /* if should start BR/EDR pairing */
//	SMP_FLAG_CT2,		    /* if should use H7 for keys derivation */

	/* Total number of flags - must be at the end */
//	SMP_NUM_FLAGS,
};

/* SMP specific context */
static struct bt_smp {

	/* Commands that remote is allowed to send */
	uint32_t			allowed_cmds;

	/* Flags for SMP state machine */
	uint32_t 			flags;

	/* Pairing Confirm PDU */
	uint8_t				pcnf[16];

	/* Local random number */
	uint8_t				prnd[16];

	/* Remote random number */
	uint8_t				rrnd[16];

	/* Temporary key */
	uint8_t				tk[16];

    /* Remote Public Key for LE SC */
    uint8_t             pkey[BT_PUB_KEY_LEN];

    /* DHKey */
//    uint8_t             dhkey[BT_DH_KEY_LEN];

    /* Remote DHKey check */
    uint8_t             e[16];

    /* MacKey */
    uint8_t             mackey[16];

    /* LE SC passkey */
	uint32_t			passkey;


	/* Type of method used for pairing */
	uint8_t				method;

	/* Pairing Request PDU */
	uint8_t				preq[7];

	/* Pairing Response PDU */
	uint8_t				prsp[7];

	/* LE SC passkey round */
	uint8_t				passkey_round;

	/* LE SC local OOB data */
	// const struct bt_le_oob_sc_data	*oobd_local;

	/* LE SC remote OOB data */
	// const struct bt_le_oob_sc_data	*oobd_remote;

	/* Local key distribution */
	uint8_t				local_dist;

	/* Remote key distribution */
	uint8_t				remote_dist;

    struct bt_conn      *conn;
	/* Delayed work for timeout handling */
	struct sys_work_delayable		work;
} smp;

static uint8_t hci_err_get(enum bt_security_err err)
{
	switch (err) {
	case BT_SECURITY_ERR_SUCCESS:
		return BT_ERR_SUCCESS;
	case BT_SECURITY_ERR_AUTH_FAIL:
		return BT_ERR_AUTH_FAIL;
	case BT_SECURITY_ERR_PIN_OR_KEY_MISSING:
		return BT_ERR_PIN_OR_KEY_MISSING;
	case BT_SECURITY_ERR_PAIR_NOT_SUPPORTED:
		return BT_ERR_PAIRING_NOT_SUPPORTED;
	case BT_SECURITY_ERR_PAIR_NOT_ALLOWED:
		return BT_ERR_PAIRING_NOT_ALLOWED;
	case BT_SECURITY_ERR_INVALID_PARAM:
		return BT_ERR_INVALID_PARAM;
	default:
		return BT_ERR_UNSPECIFIED;
	}
}

static enum bt_security_err security_err_get(uint8_t smp_err)
{
	switch (smp_err) {
	case BT_SMP_ERR_PASSKEY_ENTRY_FAILED:
	case BT_SMP_ERR_DHKEY_CHECK_FAILED:
	case BT_SMP_ERR_NUMERIC_COMP_FAILED:
	case BT_SMP_ERR_CONFIRM_FAILED:
		return BT_SECURITY_ERR_AUTH_FAIL;
	case BT_SMP_ERR_OOB_NOT_AVAIL:
		return BT_SECURITY_ERR_OOB_NOT_AVAILABLE;
	case BT_SMP_ERR_AUTH_REQUIREMENTS:
	case BT_SMP_ERR_ENC_KEY_SIZE:
		return BT_SECURITY_ERR_AUTH_REQUIREMENT;
	case BT_SMP_ERR_PAIRING_NOTSUPP:
	case BT_SMP_ERR_CMD_NOTSUPP:
		return BT_SECURITY_ERR_PAIR_NOT_SUPPORTED;
	case BT_SMP_ERR_REPEATED_ATTEMPTS:
	case BT_SMP_ERR_BREDR_PAIRING_IN_PROGRESS:
	case BT_SMP_ERR_CROSS_TRANSP_NOT_ALLOWED:
		return BT_SECURITY_ERR_PAIR_NOT_ALLOWED;
	case BT_SMP_ERR_INVALID_PARAMS:
		return BT_SECURITY_ERR_INVALID_PARAM;
	case BT_SMP_ERR_KEY_REJECTED:
		return BT_SECURITY_ERR_KEY_REJECTED;
	case BT_SMP_ERR_UNSPECIFIED:
	default:
		return BT_SECURITY_ERR_UNSPECIFIED;
	}
}

static uint8_t smp_err_get(enum bt_security_err auth_err)
{
    switch (auth_err)
    {
    case BT_SECURITY_ERR_OOB_NOT_AVAILABLE:
        return BT_SMP_ERR_OOB_NOT_AVAIL;

    case BT_SECURITY_ERR_AUTH_FAIL:
    case BT_SECURITY_ERR_AUTH_REQUIREMENT:
        return BT_SMP_ERR_AUTH_REQUIREMENTS;

    case BT_SECURITY_ERR_PAIR_NOT_SUPPORTED:
        return BT_SMP_ERR_PAIRING_NOTSUPP;

    case BT_SECURITY_ERR_INVALID_PARAM:
        return BT_SMP_ERR_INVALID_PARAMS;

    case BT_SECURITY_ERR_PIN_OR_KEY_MISSING:
    case BT_SECURITY_ERR_PAIR_NOT_ALLOWED:
    case BT_SECURITY_ERR_UNSPECIFIED:
        return BT_SMP_ERR_UNSPECIFIED;
    default:
        return 0;
    }
}

void bt_set_bondable(bool enable)
{
	bondable = enable;
}

#if defined (CONFIG_BT_ECC)
static bool le_sc_supported(void)
{
    /*
     * If controller based ECC is to be used it must support
     * "LE Read Local P-256 Public Key" and "LE Generate DH Key" commands.
     * Otherwise LE SC are not supported.
     */

    #if defined (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    if (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    {
        return false;
    }
    #endif

    return BT_CMD_TEST(bt_dev.supported_commands, 34, 1) &&
           BT_CMD_TEST(bt_dev.supported_commands, 34, 2);
}
#endif

#if defined(CONFIG_BT_FIXED_PASSKEY)
int bt_passkey_set(unsigned int passkey)
{
    if (passkey == BT_PASSKEY_INVALID)
    {
        fixed_passkey = BT_PASSKEY_INVALID;
        return 0;
    }

    if (passkey > 999999)
    {
        LOG_ERR("Passkey out of range\n");
        return -EINVAL;
    }

    fixed_passkey = passkey;
    return 0;
}
#endif /* CONFIG_BT_FIXED_PASSKEY */

#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
/*Legacy Cryptographic Functions*/
// static int smp_e(const uint8_t *key, const uint8_t *plaintext, uint8_t *enc_data)
// {
// 	struct tc_aes_key_sched_struct s;
// 	uint8_t tmp[16];

// 	if (key == NULL || plaintext == NULL || enc_data == NULL) {
// 		return -EINVAL;
// 	}

// 	sys_memcpy_swap(tmp, key, 16);
// 	if (tc_aes128_set_encrypt_key(&s, tmp) == TC_CRYPTO_FAIL) {
// 		return -EINVAL;
// 	}

// 	sys_memcpy_swap(tmp, plaintext, 16);
// 	if (tc_aes_encrypt(enc_data, tmp, &s) == TC_CRYPTO_FAIL) {
// 		return -EINVAL;
// 	}
// 	sys_mem_swap(enc_data, 16);
// 	return 0;
// }

static int smp_c1(const uint8_t *key, const uint8_t *r, const uint8_t *preq, const uint8_t *pres,
                    const bt_addr_le_t *ia, const bt_addr_le_t *ra, uint8_t *out)
{
	uint8_t p1[16], p2[16];
	int err;

	/* p1 = pres || preq || rat' || iat'*/
	p1[0] = ia->type;
	p1[1] = ra->type;
	memcpy(p1 + 2, preq, 7);
	memcpy(p1 + 9, pres, 7);

	/* c1 = e(k, e(k, r XOR p1) XOR p2) */
	for(int i = 0;i < 16;i++)
		p1[i] ^= r[i];

	err = bt_encrypt_le(key, p1, out);
	if (err) {
		return err;
	}

	/* ra is concatenated with ia and padding to generate p2 */
	/*p2 = padding || ia || ra*/
	memcpy(p2, ra->a.val, 6);
	memcpy(p2 + 6, ia->a.val, 6);
	(void)memset(p2 + 12, 0, 4);

	for(int i = 0;i < 16;i++)
		p2[i] ^= out[i];

	return bt_encrypt_le(key, p2, out);
}
#endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
static int smp_s1(const uint8_t *key, const uint8_t *r1, const uint8_t *r2, uint8_t *out)
{
	/* The most significant 64-bits of r1 are discarded to generate
	 * r1' and the most significant 64-bits of r2 are discarded to
	 * generate r2'.
	 * r1' is concatenated with r2' to generate r' which is used as
	 * the 128-bit input parameter plaintextData to security function e:
	 *
	 *    r' = r1' || r2'
	 */
	memcpy(out, r2, 8);
	memcpy(out + 8, r1, 8);

	/* s1(k, r1 , r2) = e(k, r') */
	return bt_encrypt_le(key, out, out);
}
#endif

static simple_buf_t *smp_create_pdu(uint8_t op, size_t len)
{
    struct bt_smp_hdr *hdr;
    simple_buf_t *buf;

    /* Don't if session had already timed out */
    // TODO
    buf = bt_l2cap_create_pdu(sizeof(struct bt_smp_hdr) + len);
    if (!buf)
    {
        LOG_ERR("Unable to allocate SMP buffer for op 0x%02x\n", op);
        return NULL;
    }

    hdr = simple_buf_add(buf, sizeof(*hdr));
    hdr->code = op;

    return buf;
}

static int smp_send(struct bt_conn *conn, simple_buf_t *buf)
{
	int err;
	err = bt_l2cap_send(conn, BT_L2CAP_CID_SMP, buf);
	if (err < 0)
	{
		simple_buf_free(buf);
		return err;
	}

	sys_work_reschedule(&smp.work, SMP_TIMEOUT);
	return 0;
}

static uint8_t get_encryption_key_size(struct bt_conn *conn)
{
	struct bt_smp_pairing *req, *rsp;

	req = (struct bt_smp_pairing *)&smp.preq[1];
	rsp = (struct bt_smp_pairing *)&smp.prsp[1];

	/*
	 * The smaller value of the initiating and responding devices maximum
	 * encryption key length parameters shall be used as the encryption key
	 * size.
	 */
	return MIN(req->max_key_size, rsp->max_key_size);
}

static void smp_keys_find(struct bt_conn *conn)
{
    if (!conn->le.keys)
    {
        conn->le.keys = bt_keys_find(BT_KEYS_PERIPH_LTK, conn->id, &conn->le.dst);
        if (!conn->le.keys)
        {
            conn->le.keys = bt_keys_find_irk(conn->id, &conn->le.dst);
            if (conn->le.keys)
            {
                bt_addr_le_copy(&conn->le.dst, &conn->le.keys->addr);
            }
        }
    }
}

static bool smp_keys_check(struct bt_conn *conn)
{
    if (!conn->le.keys)
    {
        return false;
    }

    if (conn->required_sec_level >= BT_SECURITY_L3 &&
        !(conn->le.keys->flags & BT_KEYS_AUTHENTICATED))
    {
        return false;
    }

    if (conn->required_sec_level >= BT_SECURITY_L4)
    {
        return false;
    }

    return true;
}

/* Check that if a new pairing procedure with an existing bond will not lower
 * the established security level of the bond.
 */
static bool update_keys_check(struct bt_conn *conn, struct bt_keys *keys)
{
	#if defined (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    if (smp.method != LEGACY_OOB)
    {
        return false;
    }
	#endif

    if (!keys || !(keys->keys & (BT_KEYS_LTK_P256 | BT_KEYS_LTK)))
    {
        return true;
    }

    if (keys->enc_size > get_encryption_key_size(conn))
    {
        return false;
    }

    if ((keys->keys & BT_KEYS_LTK_P256) && ((smp.flags & (BIT(SMP_FLAG_SC))) == 0))
    {
        return false;
    }

    if ((keys->flags & BT_KEYS_AUTHENTICATED) && smp.method == JUST_WORKS)
    {
        return false;
    }

	#if defined (CONFIG_BT_SMP_ALLOW_UNAUTH_OVERWRITE)
	if ((!(keys->flags & BT_KEYS_AUTHENTICATED) && smp.method == JUST_WORKS))
    {
		#if defined (CONFIG_BT_ID_ALLOW_UNAUTH_OVERWRITE)
        if (!(CONFIG_BT_ID_ALLOW_UNAUTH_OVERWRITE) ||(keys->id == conn->id))
        {
            return false;
        }
        #else
        if ((keys->id == conn->id))
        {
            return false;
        }
		#endif
    }
	#endif

    return true;
}

static uint8_t get_io_capa(struct bt_conn *conn)
{
	const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;

    if (!smp_auth_cb)
    {
        goto no_callbacks;
    }

    /* Passkey Confirmation is valid only for LE SC */
    if (smp_auth_cb->passkey_display && smp_auth_cb->passkey_entry &&
        (smp_auth_cb->passkey_confirm || !sc_supported))
    {
        return BT_SMP_IO_KEYBOARD_DISPLAY;
    }

    /* DisplayYesNo is useful only for LE SC */
    if (sc_supported && smp_auth_cb->passkey_display && smp_auth_cb->passkey_confirm)
    {
        return BT_SMP_IO_DISPLAY_YESNO;
    }

    if (smp_auth_cb->passkey_entry)
    {
		#if defined(CONFIG_BT_FIXED_PASSKEY)
        if (fixed_passkey != BT_PASSKEY_INVALID)
        {
            return BT_SMP_IO_KEYBOARD_DISPLAY;
        }
        else
        {
            return BT_SMP_IO_KEYBOARD_ONLY;
        }
		#else
		return BT_SMP_IO_KEYBOARD_ONLY;
		#endif
    }

    if (smp_auth_cb->passkey_display)
    {
        return BT_SMP_IO_DISPLAY_ONLY;
    }

no_callbacks:
	#if defined(CONFIG_BT_FIXED_PASSKEY)
    if (fixed_passkey != BT_PASSKEY_INVALID)
    {
        return BT_SMP_IO_DISPLAY_ONLY;
    }
    else
    {
        return BT_SMP_IO_NO_INPUT_OUTPUT;
    }
	#else
	return BT_SMP_IO_NO_INPUT_OUTPUT;
	#endif
}

static uint8_t get_auth(struct bt_conn *conn, uint8_t auth)
{
	if (sc_supported)
    {
		auth &= BT_SMP_AUTH_MASK_SC;
	}
    else
    {
		auth &= BT_SMP_AUTH_MASK;
	}

	#if defined(CONFIG_BT_SMP_ENFORCE_MITM)
	if ((get_io_capa(conn) == BT_SMP_IO_NO_INPUT_OUTPUT))
    {
		auth &= ~(BT_SMP_AUTH_MITM);
	}
    else
    {
		auth |= BT_SMP_AUTH_MITM;
        #if defined (CONFIG_BTP_TESTER)
        if (!btp_support_mitm)
        {
            auth &= ~(BT_SMP_AUTH_MITM);
        }
        #endif
	}
	#else
	auth &= ~(BT_SMP_AUTH_MITM);
	#endif

    if (bondable)
    {
        auth |= BT_SMP_AUTH_BONDING;
    }
    else
    {
        auth &= ~BT_SMP_AUTH_BONDING;
    }

	#if defined(CONFIG_BT_PASSKEY_KEYPRESS)
	auth |= BT_SMP_AUTH_KEYPRESS;
	#else
	auth &= ~BT_SMP_AUTH_KEYPRESS;
	#endif

	return auth;
}

#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
static uint8_t legacy_get_pair_method(struct bt_conn *conn, uint8_t remote_io)
{
	struct bt_smp_pairing *req, *rsp;
    uint8_t method;

    if (remote_io > BT_SMP_IO_KEYBOARD_DISPLAY)
    {
        return JUST_WORKS;
    }

    req = (struct bt_smp_pairing *)&smp.preq[1];
    rsp = (struct bt_smp_pairing *)&smp.prsp[1];

    /* if both sides have OOB data use OOB */
    if ((req->oob_flag & rsp->oob_flag) & BT_SMP_OOB_DATA_MASK)
    {
        return LEGACY_OOB;
    }

    /* if none side requires MITM use JustWorks */
    if (!((req->auth_req | rsp->auth_req) & BT_SMP_AUTH_MITM))
    {
        return JUST_WORKS;
    }

    method = gen_method_legacy[remote_io][get_io_capa(conn)];

    /* if both sides have KeyboardDisplay capabilities, initiator displays
     * and responder inputs
     */
    if (method == PASSKEY_ROLE)
    {
        if (conn->role == BT_HCI_ROLE_CENTRAL)
        {
            method = PASSKEY_DISPLAY;
        }
        else
        {
            method = PASSKEY_INPUT;
        }
    }

    return method;
}
#endif

static uint8_t get_pair_method(struct bt_conn *conn, uint8_t remote_io)
{
	#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
	if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
    {
        return legacy_get_pair_method(conn, remote_io);
    }
	#endif

	#if !defined(CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    struct bt_smp_pairing *req, *rsp;

    req = (struct bt_smp_pairing *)&smp.preq[1];
    rsp = (struct bt_smp_pairing *)&smp.prsp[1];

    if ((req->auth_req & rsp->auth_req) & BT_SMP_AUTH_SC)
    {
        /* if one side has OOB data use OOB */
        if ((req->oob_flag | rsp->oob_flag) & BT_SMP_OOB_DATA_MASK)
        {
            return LE_SC_OOB;
        }
    }

    if (remote_io > BT_SMP_IO_KEYBOARD_DISPLAY)
    {
        return JUST_WORKS;
    }

    /* if none side requires MITM use JustWorks */
    if (!((req->auth_req | rsp->auth_req) & BT_SMP_AUTH_MITM))
    {
        return JUST_WORKS;
    }

    return gen_method_sc[remote_io][get_io_capa(conn)];
	#else
    return JUST_WORKS;
	#endif
}

static bool sec_level_reachable(struct bt_conn *conn)
{
	const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;

    switch (conn->required_sec_level)
    {
    case BT_SECURITY_L1:
    case BT_SECURITY_L2:
        return true;
    case BT_SECURITY_L3:
        return get_io_capa(conn) != BT_SMP_IO_NO_INPUT_OUTPUT ||
               (smp_auth_cb && smp_auth_cb->oob_data_request);
    case BT_SECURITY_L4:
        return (get_io_capa(conn) != BT_SMP_IO_NO_INPUT_OUTPUT ||
                (smp_auth_cb && smp_auth_cb->oob_data_request)) && sc_supported;
    default:
        return false;
    }
}

static uint8_t remote_sec_level_reachable(struct bt_conn *conn)
{
	bt_security_t sec = conn->required_sec_level;

	#if defined (CONFIG_BT_SMP_SC_ONLY)
    sec = BT_SECURITY_L4;
	#endif

	#if defined (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    sec = BT_SECURITY_L3;
	#endif

    switch (sec)
    {
    case BT_SECURITY_L1:
    case BT_SECURITY_L2:
        return 0;
    case BT_SECURITY_L4:
        if (get_encryption_key_size(conn) != BT_SMP_MAX_ENC_KEY_SIZE)
        {
            return BT_SMP_ERR_ENC_KEY_SIZE;
        }

		if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
        {
            return BT_SMP_ERR_AUTH_REQUIREMENTS;
        }
        __fallthrough;
    case BT_SECURITY_L3:
        if (smp.method == JUST_WORKS)
        {
            return BT_SMP_ERR_AUTH_REQUIREMENTS;
        }

        return 0;
    default:
        return BT_SMP_ERR_UNSPECIFIED;
    }
}

static void smp_pairing_complete(struct bt_conn *conn, uint8_t status);

static void smp_timeout(struct sys_work *work)
{
   LOG_ERR("SMP Timeout\n");

    smp_pairing_complete(smp.conn, BT_SMP_ERR_UNSPECIFIED);

    /* smp_pairing_complete clears flags so setting timeout flag must come
     * after it.
     */
    WRITE_BIT(smp.flags, SMP_FLAG_TIMEOUT, 1);
}

static int smp_init(struct bt_conn *conn)
{
    /* Initialize SMP context exluding L2CAP channel context and anything
     * else declared after.
     */
    //TODO: May have to re-consider the logic here
    // (void)memset(&smp, 0, sizeof(smp));
    (void)memset(&smp, 0, offsetof(struct bt_smp, conn));
    smp.conn = conn;

    uint32_t rnd_val =  REG_RD(0x42000104);
    rnd_val |= ((rnd_val * rnd_val) << 16);

    *(uint32_t *)smp.prnd = rnd_val;
    *(uint32_t *)(smp.prnd + 4)  = (rnd_val << 3) | (rnd_val >> 3);
    *(uint32_t *)(smp.prnd + 8)  = (rnd_val << 6) | (rnd_val >> 6);
    *(uint32_t *)(smp.prnd + 12) = (rnd_val << 9) | (rnd_val >> 9);

    /* Generate local random number */
    // if (bt_hci_le_rand(smp.prnd, 16))
    // {
    //     LOG_ERR("Failed to generate local random number\n");
    //     return BT_SMP_ERR_UNSPECIFIED;
    // }

	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_FAIL, 1);

	#if !defined(CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    #if defined (CONFIG_BT_ECC)
	sc_public_key = bt_pub_key_get();
    #else
    sc_public_key = NULL;
	#endif
    #endif

    return 0;
}

static void smp_reset(struct bt_conn *conn)
{
	/* Clear flags fle_sc_supportedeling of timeout fails. The SMP context
     * shall be marked as timed out in that case.
     */
	smp.flags = 0;

    /* If canceling fails the timeout handler will set the timeout flag and
     * mark the it as timed out. No new pairing procedures shall be started
     * on this connection if that happens.
     */
    (void)sys_work_cancel_delayable(&smp.work);

    smp.method = JUST_WORKS;    // TS_SMP_DFT_METHOD;
	smp.allowed_cmds = 0;

    // conn->le.keys = NULL;

	#if defined (CONFIG_BT_CENTRAL)
    if (conn->role == BT_HCI_ROLE_CENTRAL)
    {
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_SECURITY_REQUEST, 1);
        return;
    }
	#endif

	#if defined (CONFIG_BT_PERIPHERAL)
    WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_REQ, 1);
	#endif
}

void bt_smp_connected(struct bt_conn *conn)
{
    LOG_DBG("SMP Connected");

    smp_keys_find(conn);

    sys_work_init_delayable(&smp.work, smp_timeout);
    smp_reset(conn);
}

void bt_smp_disconnected(struct bt_conn *conn)
{
    LOG_DBG("SMP Disconnected");

    struct bt_keys *keys = conn->le.keys;

    /* Channel disconnected callback is always called from a work handler
     * so canceling of the timeout work should always succeed.
     */
    (void)sys_work_cancel_delayable(&smp.work);

    if (((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0) ||
        ((smp.flags & (BIT(SMP_FLAG_ENC_PENDING))) != 0) ||
        ((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) != 0))
    {
        /* reset context and report */
        smp_pairing_complete(conn, BT_SMP_ERR_UNSPECIFIED);
    }

    if (keys)
    {
        /*
         * If debug keys were used for pairing remove them.
         * No keys indicate no bonding so free keys storage.
         */
        #if defined (CONFIG_BT_STORE_DEBUG_KEYS)
        if (!keys->keys)
        {
            bt_keys_clear(keys);
        }
        #else
        if (!keys->keys || (keys->flags & BT_KEYS_DEBUG))
        {
            bt_keys_clear(keys);
        }
        #endif

        keys->id = 0xFF; //free key buf
    }

    (void)memset(&smp, 0, sizeof(smp));
}

static uint8_t legacy_request_tk(struct bt_conn *conn)
{
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;
    struct bt_keys *keys;
    uint32_t passkey;

    /*
     * Fail if we have keys that are stronger than keys that will be
     * distributed in new pairing. This is to avoid replacing authenticated
     * keys with unauthenticated ones.
     */
    keys = conn->le.keys;
    if (keys && (keys->flags & BT_KEYS_AUTHENTICATED) && smp.method == JUST_WORKS)
    {
        LOG_ERR("JustWorks failed, authenticated keys present\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    switch (smp.method)
    {
    //Currently remove unsupported LEGACY_OOB method
    case PASSKEY_DISPLAY:
		#if defined(CONFIG_BT_FIXED_PASSKEY)
        if (fixed_passkey != BT_PASSKEY_INVALID)
        {
            passkey = fixed_passkey;
        }
        else if (bt_hci_le_rand(&passkey, sizeof(passkey)))
        {
            return BT_SMP_ERR_UNSPECIFIED;
        }
		#else
		if (bt_hci_le_rand(&passkey, sizeof(passkey)))
        {
            return BT_SMP_ERR_UNSPECIFIED;
        }

        passkey %= 1000000;
		#endif

		#if defined (CONFIG_BT_LOG_SNIFFER_INFO)
        LOG_INF("Legacy passkey %u", passkey);
		#endif

        if (smp_auth_cb && smp_auth_cb->passkey_display)
        {
            WRITE_BIT(smp.flags, SMP_FLAG_DISPLAY, 1);
            smp_auth_cb->passkey_display(conn, passkey);
        }

        sys_put_le32(passkey, smp.tk);

        break;
    case PASSKEY_INPUT:
        WRITE_BIT(smp.flags, SMP_FLAG_USER, 1);
        smp_auth_cb->passkey_entry(conn);
        break;
    case JUST_WORKS:
        break;
    default:
        LOG_ERR("Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }

    return 0;
}

#if defined(CONFIG_BT_PERIPHERAL)
static uint8_t send_pairing_rsp(struct bt_conn *conn)
{
    LOG_DBG("send pairing rsp\n");
	struct bt_smp_pairing *rsp;
	simple_buf_t *rsp_buf;

	rsp_buf = smp_create_pdu(BT_SMP_CMD_PAIRING_RSP, sizeof(*rsp));
	if (!rsp_buf) {
		return BT_SMP_ERR_UNSPECIFIED;
	}

	rsp = simple_buf_add(rsp_buf, sizeof(*rsp));
	memcpy(rsp, smp.prsp + 1, sizeof(*rsp));

	smp_send(conn, rsp_buf);

	return 0;
}

static uint8_t legacy_pairing_req(struct bt_conn *conn)
{
	const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;
    uint8_t ret;

    LOG_DBG("legacy pairing req\n");

    ret = legacy_request_tk(conn);
    if (ret)
    {
        return ret;
    }

    /* ask for consent if pairing is not due to sending SecReq*/
    if ((DISPLAY_FIXED(&smp) || smp.method == JUST_WORKS) &&
        ((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) == 0) &&
        smp_auth_cb && smp_auth_cb->pairing_confirm)
    {
		WRITE_BIT(smp.flags, SMP_FLAG_USER, 1);
        smp_auth_cb->pairing_confirm(conn);
        return 0;
    }

	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_CONFIRM, 1);
	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_KEYPRESS_NOTIFY, 1);
    return send_pairing_rsp(conn);
}
#endif /* CONFIG_BT_PERIPHERAL */

#if defined(CONFIG_BT_PERIPHERAL)
static uint8_t smp_pairing_req(struct bt_conn *conn, simple_buf_t *buf)
{
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;

    struct bt_smp_pairing *req = (void *)buf->data;
    struct bt_smp_pairing *rsp;
    uint8_t err;

    LOG_DBG("paring req: io_capability 0x%02X, oob_flag 0x%02X, auth_req 0x%02X, "
            "max_key_size 0x%02X, init_key_dist 0x%02X, resp_key_dist 0x%02X",
            req->io_capability, req->oob_flag, req->auth_req, req->max_key_size, req->init_key_dist,
            req->resp_key_dist);

    if ((req->max_key_size > BT_SMP_MAX_ENC_KEY_SIZE) ||
        (req->max_key_size < BT_SMP_MIN_ENC_KEY_SIZE))
    {
        return BT_SMP_ERR_ENC_KEY_SIZE;
    }

    conn->le.keys = bt_keys_get_addr(conn->id, &conn->le.dst);
    if (!conn->le.keys)
    {
        LOG_DBG("Unable to get keys\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    /* If we already sent a security request then the SMP context
     * is already initialized.
     */
	if ((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) == 0)
    {
        int ret = smp_init(conn);

        if (ret)
        {
            return ret;
        }
    }

    /* Store req for later use */
    smp.preq[0] = BT_SMP_CMD_PAIRING_REQ;
    memcpy(smp.preq + 1, req, sizeof(*req));

    /* create rsp, it will be used later on */
    smp.prsp[0] = BT_SMP_CMD_PAIRING_RSP;
    rsp = (struct bt_smp_pairing *)&smp.prsp[1];

    rsp->auth_req = get_auth(conn, req->auth_req);
    rsp->io_capability = get_io_capa(conn);
    rsp->oob_flag = oobd_present ? BT_SMP_OOB_PRESENT : BT_SMP_OOB_NOT_PRESENT;
    rsp->max_key_size = BT_SMP_MAX_ENC_KEY_SIZE;
    rsp->init_key_dist = (req->init_key_dist & RECV_KEYS);
    rsp->resp_key_dist = (req->resp_key_dist & SEND_KEYS);

    if ((rsp->auth_req & BT_SMP_AUTH_SC) && (req->auth_req & BT_SMP_AUTH_SC))
    {
		WRITE_BIT(smp.flags, SMP_FLAG_SC, 1);

        rsp->init_key_dist &= RECV_KEYS_SC;
        rsp->resp_key_dist &= SEND_KEYS_SC;
    }

    if ((rsp->auth_req & BT_SMP_AUTH_BONDING) && (req->auth_req & BT_SMP_AUTH_BONDING))
    {
        LOG_DBG("auth req bonding");
		WRITE_BIT(smp.flags, SMP_FLAG_BOND, 1);
    }
	#if defined (CONFIG_BT_BONDING_REQUIRED)
    else if (CONFIG_BT_BONDING_REQUIRED)
    {
        /* Reject pairing req if not both intend to bond */
        LOG_DBG("Bonding required\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }
	#endif
    else
    {
        rsp->init_key_dist = 0;
        rsp->resp_key_dist = 0;
    }

    smp.local_dist = rsp->resp_key_dist;
    smp.remote_dist = rsp->init_key_dist;

	WRITE_BIT(smp.flags, SMP_FLAG_PAIRING, 1);

    smp.method = get_pair_method(conn, req->io_capability);
    LOG_DBG("Pairing method: %u", smp.method);

    if (!update_keys_check(conn, conn->le.keys))
    {
        return BT_SMP_ERR_AUTH_REQUIREMENTS;
    }

    err = remote_sec_level_reachable(conn);
    if (err)
    {
        return err;
    }

    LOG_DBG("rsp: io_capability 0x%02X, oob_flag 0x%02X, auth_req 0x%02X, "
            "max_key_size 0x%02X, init_key_dist 0x%02X, resp_key_dist 0x%02X",
            rsp->io_capability, rsp->oob_flag, rsp->auth_req, rsp->max_key_size, rsp->init_key_dist,
            rsp->resp_key_dist);

	if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
    {
		#if defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
        return BT_SMP_ERR_AUTH_REQUIREMENTS;
		#else
        return legacy_pairing_req(conn);
		#endif /* CONFIG_BT_SMP_SC_PAIR_ONLY */
    }

	#if defined (CONFIG_BT_SMP_SC_PAIR_ONLY)
    if (!(CONFIG_BT_SMP_SC_PAIR_ONLY) &&
        (DISPLAY_FIXED(&smp) || smp.method == JUST_WORKS) &&
        ((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) == 0)  && smp_auth_cb &&
        smp_auth_cb->pairing_confirm)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_USER, 1);
    	smp_auth_cb->pairing_confirm(conn);
    	return 0;
    }
	#else
    if ((DISPLAY_FIXED(&smp) || smp.method == JUST_WORKS) &&
        ((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) == 0)  && smp_auth_cb &&
        smp_auth_cb->pairing_confirm)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_USER, 1);
    	smp_auth_cb->pairing_confirm(conn);
    	return 0;
    }
	#endif

	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PUBLIC_KEY, 1);

    return send_pairing_rsp(conn);
}
#else
static uint8_t smp_pairing_req(struct bt_conn *conn, simple_buf_t *buf)
{
    return BT_SMP_ERR_CMD_NOTSUPP;
}
#endif /* CONFIG_BT_PERIPHERAL */

#if defined(CONFIG_BT_PERIPHERAL)
static uint8_t smp_pairing_rsp(struct bt_conn *conn, simple_buf_t *buf)
{
	return BT_SMP_ERR_CMD_NOTSUPP;
}
#endif

static uint8_t smp_send_pairing_confirm(struct bt_conn *conn)
{
    struct bt_smp_pairing_confirm *req;
    simple_buf_t *buf;
    uint8_t r;

    switch (smp.method)
    {
    case PASSKEY_CONFIRM:
    case JUST_WORKS:
        r = 0U;
        break;
    case PASSKEY_DISPLAY:
    case PASSKEY_INPUT:
        /*
         * In the Passkey Entry protocol, the most significant
         * bit of Z is set equal to one and the least
         * significant bit is made up from one bit of the
         * passkey e.g. if the passkey bit is 1, then Z = 0x81
         * and if the passkey bit is 0, then Z = 0x80.
         */
        r = (smp.passkey >> smp.passkey_round) & 0x01;
        r |= 0x80;
        break;
    default:
        LOG_ERR("Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }

    buf = smp_create_pdu(BT_SMP_CMD_PAIRING_CONFIRM, sizeof(*req));
    if (!buf)
    {
        return BT_SMP_ERR_UNSPECIFIED;
    }

    req = simple_buf_add(buf, sizeof(*req));

    bt_crypto_f4(sc_public_key, smp.pkey, smp.prnd, r, req->val);
    // if (bt_crypto_f4(sc_public_key, smp.pkey, smp.prnd, r, req->val))
    // {
    //     LOG_DBG("Failed to calculate confirm value\n");
    //     simple_buf_free(buf);
    //     return BT_SMP_ERR_UNSPECIFIED;
    // }

    smp_send(conn, buf);
    WRITE_BIT(smp.flags, SMP_FLAG_CFM_DELAYED, 0);

    return 0;
}

#if !defined (CONFIG_BT_SMP_SC_PAIR_ONLY)
static uint8_t legacy_send_pairing_confirm(struct bt_conn *conn)
{
    LOG_DBG("legacy send pairing confirm");
    struct bt_smp_pairing_confirm *req;
    simple_buf_t *buf;

    buf = smp_create_pdu(BT_SMP_CMD_PAIRING_CONFIRM, sizeof(*req));
    if (!buf)
    {
        return BT_SMP_ERR_UNSPECIFIED;
    }

    req = simple_buf_add(buf, sizeof(*req));

    if (smp_c1(smp.tk, smp.prnd, smp.preq, smp.prsp, &conn->le.init_addr, &conn->le.resp_addr, req->val))
    {
        LOG_ERR("   --> Failed to calculate confirm value\n");
        simple_buf_free(buf);
        return BT_SMP_ERR_UNSPECIFIED;
    }
    smp_send(conn, buf);
    WRITE_BIT(smp.flags, SMP_FLAG_CFM_DELAYED, 0);

    return 0;
}

static uint8_t legacy_pairing_confirm(struct bt_conn *conn)
{
    LOG_DBG("legacy pairing confirm");

	#if defined (CONFIG_BT_CENTRAL)
    if (conn->role == BT_HCI_ROLE_CENTRAL)
    {
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_CONFIRM, 1);
        return legacy_send_pairing_confirm(conn);
    }
	#endif

	#if defined (CONFIG_BT_PERIPHERAL)
    if ((smp.flags & (BIT(SMP_FLAG_USER))) == 0)
    {
        LOG_DBG("   --> Ready to exchange random values\n");
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
        return legacy_send_pairing_confirm(conn);
    }
    WRITE_BIT(smp.flags, SMP_FLAG_CFM_DELAYED, 1);
	#endif

    return 0;
}
#endif

static uint8_t smp_send_pairing_random(struct bt_conn *conn)
{
    LOG_DBG("smp send pairing random");
    struct bt_smp_pairing_random *req;
    simple_buf_t *rsp_buf;

    rsp_buf = smp_create_pdu(BT_SMP_CMD_PAIRING_RANDOM, sizeof(*req));
    if (!rsp_buf)
    {
        return BT_SMP_ERR_UNSPECIFIED;
    }

    req = simple_buf_add(rsp_buf, sizeof(*req));
    memcpy(req->val, smp.prnd, sizeof(req->val));

    smp_send(conn, rsp_buf);

    return 0;
}

static uint8_t smp_pairing_confirm(struct bt_conn *conn, simple_buf_t *buf)
{
    struct bt_smp_pairing_confirm *req = (void *)buf->data;

    LOG_DBG("smp pairing confirm");
    WRITE_BIT(smp.flags, SMP_FLAG_DISPLAY, 0);

    memcpy(smp.pcnf, req->val, sizeof(smp.pcnf));

	#if defined (CONFIG_BT_CENTRAL)
	if (conn->role == BT_HCI_ROLE_CENTRAL)
    {
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
        return smp_send_pairing_random(conn);
    }
	#endif

	#if !defined(CONFIG_BT_PERIPHERAL)
    return 0;
	#endif

	#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
	if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
    {
        return legacy_pairing_confirm(conn);
    }
	#endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

    switch (smp.method)
    {
    case PASSKEY_DISPLAY:
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
        return smp_send_pairing_confirm(conn);
    case PASSKEY_INPUT:
		if ((smp.flags & (BIT(SMP_FLAG_USER))) != 0)
        {
            WRITE_BIT(smp.flags, SMP_FLAG_CFM_DELAYED, 1);
            return 0;
        }
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
        return smp_send_pairing_confirm(conn);
    case JUST_WORKS:
    case PASSKEY_CONFIRM:
    default:
        LOG_ERR("   --> Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }
}

#if !defined (CONFIG_BT_SMP_SC_PAIR_ONLY)
static uint8_t legacy_pairing_random(struct bt_conn *conn)
{
    uint8_t tmp[16];
    int err;

    LOG_DBG("legacy pairing random");

    /* calculate confirmation */
    err = smp_c1(smp.tk, smp.rrnd, smp.preq, smp.prsp, &conn->le.init_addr, &conn->le.resp_addr, tmp);
    if (err)
    {
        LOG_ERR("   --> Calculate remote confirm value failed\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    if (memcmp(smp.pcnf, tmp, sizeof(smp.pcnf)))
    {
        LOG_ERR("   --> Confirm value did not match");
        return BT_SMP_ERR_CONFIRM_FAILED;
    }

	#if defined(CONFIG_BT_PERIPHERAL)
    err = smp_s1(smp.tk, smp.prnd, smp.rrnd, tmp);
    if (err)
    {
        LOG_ERR("Calculate STK failed\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    memcpy(smp.tk, tmp, sizeof(smp.tk));

	WRITE_BIT(smp.flags, SMP_FLAG_ENC_PENDING, 1);

    return smp_send_pairing_random(conn);
	#endif

    return 0;
}
#endif

static uint8_t sc_smp_check_confirm(struct bt_conn *conn)
{
    uint8_t cfm[16];
    uint8_t r;

    switch (smp.method)
    {
    case LE_SC_OOB:
        return 0;
    case PASSKEY_CONFIRM:
    case JUST_WORKS:
        r = 0U;
        break;
    case PASSKEY_DISPLAY:
    case PASSKEY_INPUT:
        /*
         * In the Passkey Entry protocol, the most significant
         * bit of Z is set equal to one and the least
         * significant bit is made up from one bit of the
         * passkey e.g. if the passkey bit is 1, then Z = 0x81
         * and if the passkey bit is 0, then Z = 0x80.
         */
        r = (smp.passkey >> smp.passkey_round) & 0x01;
        r |= 0x80;
        break;
    default:
        LOG_ERR("Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }

    bt_crypto_f4(smp.pkey, sc_public_key, smp.rrnd, r, cfm);
    // if (bt_crypto_f4(smp.pkey, sc_public_key, smp.rrnd, r, cfm))
    // {
    //     LOG_ERR("Calculate confirm failed\n");
    //     return BT_SMP_ERR_UNSPECIFIED;
    // }

    if (memcmp(smp.pcnf, cfm, 16))
    {
        return BT_SMP_ERR_CONFIRM_FAILED;
    }

    return 0;
}

static uint8_t smp_pairing_random(struct bt_conn *conn, simple_buf_t *buf)
{
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;
    struct bt_smp_pairing_random *req = (void *)buf->data;
    uint32_t passkey;
    uint8_t err;

    LOG_DBG("smp pairing random\n");

    memcpy(smp.rrnd, req->val, sizeof(smp.rrnd));

	#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
	if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
    {
        return legacy_pairing_random(conn);
    }
	#endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

	#if defined(CONFIG_BT_PERIPHERAL)
    switch (smp.method)
    {
    case PASSKEY_CONFIRM:
        bt_crypto_g2(smp.pkey, sc_public_key, smp.rrnd, smp.prnd, &passkey);
        // if (bt_crypto_g2(smp.pkey, sc_public_key, smp.rrnd, smp.prnd, &passkey))
        // {
        //     LOG_DBG("Failed to calculate passkey for numeric comparison\n");
        //     return BT_SMP_ERR_UNSPECIFIED;
        // }

		WRITE_BIT(smp.flags, SMP_FLAG_USER, 1);
        smp_auth_cb->passkey_confirm(conn, passkey);
        break;
    case JUST_WORKS:
        break;
    case PASSKEY_DISPLAY:
    case PASSKEY_INPUT:
        err = sc_smp_check_confirm(conn);
        if (err)
        {
            return err;
        }

		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_CONFIRM, 1);
        err = smp_send_pairing_random(conn);
        if (err)
        {
            return err;
        }

        smp.passkey_round++;
        if (smp.passkey_round == 20U)
        {
			WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_DHKEY_CHECK, 1);
			WRITE_BIT(smp.flags, SMP_FLAG_DHCHECK_WAIT, 1);
            return 0;
        }

        if (bt_hci_le_rand(smp.prnd, 16))
        {
            return BT_SMP_ERR_UNSPECIFIED;
        }

        return 0;
    //Currently remove unsupported LE_SC_OOB method
    default:
        LOG_ERR("Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }

	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_DHKEY_CHECK, 1);
	WRITE_BIT(smp.flags, SMP_FLAG_DHCHECK_WAIT, 1);
    return smp_send_pairing_random(conn);
	#else
    return BT_SMP_ERR_PAIRING_NOTSUPP;
	#endif /* CONFIG_BT_PERIPHERAL */
}

#if defined(CONFIG_BT_PERIPHERAL)
static int smp_send_security_req(struct bt_conn *conn)
{
    struct bt_smp_security_request *req;
    simple_buf_t *req_buf;
    int err;

    LOG_DBG("smp send security req");
    if (!conn)
    {
        return -ENOTCONN;
    }

    /* SMP Timeout */
	if ((smp.flags & (BIT(SMP_FLAG_TIMEOUT))) != 0)
    {
        return -EIO;
    }

    /* pairing is in progress */
	if ((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0)
    {
        return -EBUSY;
    }

	if ((smp.flags & (BIT(SMP_FLAG_ENC_PENDING))) != 0)
    {
        return -EBUSY;
    }

    /* early verify if required sec level if reachable */
    if (!(sec_level_reachable(conn) || smp_keys_check(conn)))
    {
        return -EINVAL;
    }

    smp_keys_find(conn);

    if (!conn->le.keys)
    {
        conn->le.keys = bt_keys_get_addr(conn->id, &conn->le.dst);
        if (!conn->le.keys)
        {
            return -ENOMEM;
        }
    }

    if (smp_init(conn) != 0)
    {
        LOG_ERR("   --> Failed to initialize SMP\n");
        return -ENOBUFS;
    }

    req_buf = smp_create_pdu(BT_SMP_CMD_SECURITY_REQUEST, sizeof(*req));
    if (!req_buf)
    {
        return -ENOBUFS;
    }

    req = simple_buf_add(req_buf, sizeof(*req));
    req->auth_req = get_auth(conn, BT_SMP_AUTH_DEFAULT);

    LOG_DBG("   --> Auth_req = %02x\n", req->auth_req);

    /* SMP timer is not restarted for SecRequest so don't use smp_send */
	err = bt_l2cap_send(conn, BT_L2CAP_CID_SMP, req_buf);
	if (err < 0)
	{
		LOG_ERR("   --> Failed to send security request through SMP L2CAP channel\n");
        simple_buf_free(req_buf);
        return err;
	}

	WRITE_BIT(smp.flags, SMP_FLAG_SEC_REQ, 1);
	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_REQ, 1);

    return 0;
}
#endif

int bt_smp_start_security(struct bt_conn *conn)
{
    switch (conn->role)
    {
	#if defined(CONFIG_BT_PERIPHERAL)
    case BT_HCI_ROLE_PERIPHERAL:
        return smp_send_security_req(conn);
    #endif /* CONFIG_BT_PERIPHERAL */
    default:
        return -EINVAL;
    }
}

/* Note: This function not only does set the status but also calls smp_reset
 * at the end which clears any flags previously set.
 */
static void smp_pairing_complete(struct bt_conn *conn, uint8_t status)
{
    LOG_DBG("pairing status %s[%x]", (0 == status) ? "done" : "fail", status);

    if (!status)
    {
        LOG_DBG("Pairing Complete\n");
		bool bond_flag = ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0);
        struct bt_conn_auth_info_cb *smp_auth_info = bt_auth_info;

		#if defined (CONFIG_BT_LOG_SNIFFER_INFO)
        bt_keys_show_sniffer_info(conn->le.keys, NULL); //TODO1: Not implemented yet
		#endif

        if (bond_flag && conn->le.keys)
        {
            bt_keys_store(conn->le.keys); //TODO: Not fully implemented yet
        }

		if (smp_auth_info && smp_auth_info->pairing_complete){
			smp_auth_info->pairing_complete(conn, bond_flag);
		}
    }
    else
    {
        LOG_DBG("Pairing Failed\n");
        enum bt_security_err security_err = security_err_get(status);

        /* Clear the key pool entry in case of pairing failure if the
         * keys already existed before the pairing procedure or the
         * pairing failed during key distribution.
         */
        if (conn->le.keys &&
            (!conn->le.keys->enc_size || ((smp.flags & (BIT(SMP_FLAG_KEYS_DISTR))) != 0)))
        {
            bt_keys_clear(conn->le.keys); //TODO: Not fully implemented yet
            conn->le.keys = NULL;
        }

		if ((smp.flags & (BIT(SMP_FLAG_KEYS_DISTR))) == 0)
        {
            bt_conn_security_changed(conn, hci_err_get(security_err), security_err);
        }

        /* Check SMP_FLAG_PAIRING as bt_conn_security_changed may
         * have called the pairing_failed callback already.
         */
		if ((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0)
        {
            struct bt_conn_auth_info_cb *smp_auth_info = bt_auth_info;

            if (smp_auth_info && smp_auth_info->pairing_failed)
            {
                smp_auth_info->pairing_failed(conn, security_err);
            }
        }
    }

    smp_reset(conn);

    if (conn->sec_level != conn->required_sec_level)
    {
        bt_smp_start_security(conn);
    }
}

static int smp_error(struct bt_conn *conn, uint8_t reason)
{
    struct bt_smp_pairing_fail *rsp;
    simple_buf_t *buf;

    if (((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0) ||
        ((smp.flags & (BIT(SMP_FLAG_ENC_PENDING))) != 0) ||
        ((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) != 0))
    {
        /* reset context and report */
        smp_pairing_complete(conn, reason);
    }

    /* By spec, SMP "pairing process" completes successfully when the last
     * key to distribute is acknowledged at link-layer.
     */
    if (((smp.flags & (BIT(SMP_FLAG_KEYS_DISTR))) != 0) &&
                                !smp.local_dist && !smp.remote_dist)
    {
        LOG_WRN("SMP does not allow a pairing failure at this point. Known issue. "
                "Disconnecting instead.\n");
        /* We are probably here because we are, as a peripheral, rejecting a pairing based
         * on the central's identity address information, but that was the last key to
         * be transmitted. In that case, the pairing process is already completed.
         * The SMP protocol states that the pairing process is completed the moment the
         * peripheral link-layer confirmed the reception of the PDU with the last key.
         */
        bt_conn_disconnect(conn, BT_ERR_AUTH_FAIL);
        return 0;
    }

    buf = smp_create_pdu(BT_SMP_CMD_PAIRING_FAIL, sizeof(*rsp));
    if (!buf)
    {
        return -ENOBUFS;
    }

    rsp = simple_buf_add(buf, sizeof(*rsp));
    rsp->reason = reason;

    /* SMP timer is not restarted for PairingFailed so don't use smp_send */
    if (bt_l2cap_send(conn, BT_L2CAP_CID_SMP, buf))
    {
        simple_buf_free(buf);
    }

    return 0;
}

static uint8_t smp_pairing_failed(struct bt_conn *conn, simple_buf_t *buf)
{
    bool pair_cancel = false;
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;
    struct bt_smp_pairing_fail *req = (void *)buf->data;

    LOG_ERR("pairing failed (peer reason 0x%x)", req->reason);

    if (((smp.flags & (BIT(SMP_FLAG_USER))) != 0))
    {
		WRITE_BIT(smp.flags, SMP_FLAG_USER, 0);
        pair_cancel = true;
    }
    else if (((smp.flags & (BIT(SMP_FLAG_DISPLAY))) != 0))
    {
		WRITE_BIT(smp.flags, SMP_FLAG_DISPLAY, 0);
        pair_cancel = true;
    }

    if (pair_cancel) {
        if (smp_auth_cb && smp_auth_cb->cancel)
        {
            smp_auth_cb->cancel(conn);
        }
    }

    smp_pairing_complete(conn, req->reason);

    /* return no error to avoid sending Pairing Failed in response */
    return 0;
}

static uint8_t smp_encrypt_info(struct bt_conn *conn, simple_buf_t *buf)
{
    LOG_DBG("smp encryptinfo\n");

	if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
    {
        struct bt_smp_encrypt_info *req = (void *)buf->data;
        struct bt_keys *keys;

        keys = bt_keys_get_type(BT_KEYS_LTK, conn->id, &conn->le.dst);
        if (!keys)
        {
            LOG_ERR("Unable to get keys\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        memcpy(keys->ltk.val, req->ltk, 16);
    }

	WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_CENTRAL_IDENT, 1);

    return 0;
}

#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
static void legacy_distribute_keys(struct bt_conn *conn)
{
    struct bt_keys *keys = conn->le.keys;

    if (smp.local_dist & BT_SMP_DIST_ENC_KEY)
    {
        struct bt_smp_encrypt_info *info;
        struct bt_smp_central_ident *ident;
        simple_buf_t *buf;
        /* Use struct to get randomness in single call to bt_hci_le_rand */
        struct
        {
            uint8_t key[16];
            uint8_t rand[8];
            uint8_t ediv[2];
        } rand;

        if (bt_hci_le_rand((void *)&rand, sizeof(rand)))
        {
            LOG_ERR("Unable to get random bytes\n");
            return;
        }

        buf = smp_create_pdu(BT_SMP_CMD_ENCRYPT_INFO, sizeof(*info));
        if (!buf)
        {
            LOG_ERR("Unable to allocate Encrypt Info buffer\n");
            return;
        }

        info = simple_buf_add(buf, sizeof(*info));

        /* distributed only enc_size bytes of key */
        memcpy(info->ltk, rand.key, keys->enc_size);
        if (keys->enc_size < sizeof(info->ltk))
        {
            (void)memset(info->ltk + keys->enc_size, 0, sizeof(info->ltk) - keys->enc_size);
        }

        smp_send(conn, buf);

        buf = smp_create_pdu(BT_SMP_CMD_CENTRAL_IDENT, sizeof(*ident));
        if (!buf)
        {
            LOG_ERR("Unable to allocate Central Ident buffer\n");
            return;
        }

        ident = simple_buf_add(buf, sizeof(*ident));
        memcpy(ident->rand, rand.rand, sizeof(ident->rand));
        memcpy(ident->ediv, rand.ediv, sizeof(ident->ediv));

        smp_send(conn, buf);

        if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
        {
            bt_keys_add_type(keys, BT_KEYS_PERIPH_LTK);

            memcpy(keys->periph_ltk.val, rand.key, sizeof(keys->periph_ltk.val));
            memcpy(keys->periph_ltk.rand, rand.rand, sizeof(keys->periph_ltk.rand));
            memcpy(keys->periph_ltk.ediv, rand.ediv, sizeof(keys->periph_ltk.ediv));
        }
    }
}
#endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

static uint8_t bt_smp_distribute_keys(struct bt_conn *conn)
{
    LOG_DBG("Start to distribute keys\n");
    struct bt_keys *keys = conn->le.keys;

    if (!keys)
    {
        LOG_ERR("No keys space\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    #if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
    /* Distribute legacy pairing specific keys */
    if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
    {
        legacy_distribute_keys(conn);
        smp.local_dist &= ~BT_SMP_DIST_ENC_KEY; // TODO
    }
    #endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

//#if defined(CONFIG_BT_PRIVACY)
    if (smp.local_dist & BT_SMP_DIST_ID_KEY)
    {
        struct bt_smp_ident_info *id_info;
        struct bt_smp_ident_addr_info *id_addr_info;
        simple_buf_t *buf;

        buf = smp_create_pdu(BT_SMP_CMD_IDENT_INFO, sizeof(*id_info));
        if (!buf)
        {
            LOG_ERR("Unable to allocate Ident Info buffer\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        id_info = simple_buf_add(buf, sizeof(*id_info));
        #if defined(CONFIG_BT_PRIVACY)
        memcpy(id_info->irk, bt_dev.irk[conn->id], 16);
        #else
        /*
        TODO: Currently send all-zero IRK to remote device; may switch back to the original version:
        only send IRK when it is not zero
        */
        memset(id_info->irk, 0, 16);
        #endif

        smp_send(conn, buf);

        buf = smp_create_pdu(BT_SMP_CMD_IDENT_ADDR_INFO, sizeof(*id_addr_info));
        if (!buf)
        {
            LOG_ERR("Unable to allocate Ident Addr Info buffer\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        id_addr_info = simple_buf_add(buf, sizeof(*id_addr_info));
        #if defined (CONFIG_BT_PRIVACY)
        bt_addr_le_copy(&id_addr_info->addr, &bt_dev.id_addr[conn->id]);
        #else
        bt_addr_le_copy(&id_addr_info->addr, &bt_dev.public_addr);
        #endif

        smp_send(conn, buf);
        smp.local_dist &= ~BT_SMP_DIST_ID_KEY;
    }
// #endif /* CONFIG_BT_PRIVACY */

#if defined(CONFIG_BT_SIGNING)
    if (smp.local_dist & BT_SMP_DIST_SIGN_KEY)
    {
        struct bt_smp_signing_info *info;
        simple_buf_t *buf;

        buf = smp_create_pdu(BT_SMP_CMD_SIGNING_INFO, sizeof(*info));
        if (!buf)
        {
            LOG_ERR("Unable to allocate Signing Info buffer\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        info = simple_buf_add(buf, sizeof(*info));

        if (bt_hci_le_rand(info->csrk, sizeof(info->csrk)))
        {
            return BT_SMP_ERR_UNSPECIFIED;
        }

        if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
        {
            bt_keys_add_type(keys, BT_KEYS_LOCAL_CSRK);
            memcpy(keys->local_csrk.val, info->csrk, 16);
            keys->local_csrk.cnt = 0U;
        }

        smp_send(conn, buf);
        smp.local_dist &= ~BT_SMP_DIST_SIGN_KEY;
    }
#endif /* CONFIG_BT_SIGNING */

    return 0;
}

static uint8_t smp_central_ident(struct bt_conn *conn, simple_buf_t *buf)
{
    LOG_DBG("smp central ident\n");

	if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
    {
        struct bt_smp_central_ident *req = (void *)buf->data;
        struct bt_keys *keys;

        keys = bt_keys_get_type(BT_KEYS_LTK, conn->id, &conn->le.dst);
        if (!keys)
        {
            LOG_ERR("Unable to get keys\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        memcpy(keys->ltk.ediv, req->ediv, sizeof(keys->ltk.ediv));
        memcpy(keys->ltk.rand, req->rand, sizeof(req->rand));
    }

    smp.remote_dist &= ~BT_SMP_DIST_ENC_KEY;

    if (smp.remote_dist & BT_SMP_DIST_ID_KEY)
    {
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_IDENT_INFO, 1);
    }
    else if (smp.remote_dist & BT_SMP_DIST_SIGN_KEY)
    {
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_SIGNING_INFO, 1);
    }

	#if defined(CONFIG_BT_CENTRAL)
    if (((CONFIG_BT_CENTRAL && conn->role) == BT_HCI_ROLE_CENTRAL) && !smp.remote_dist)
    {
        uint8_t err = bt_smp_distribute_keys(conn);
        if (err)
        {
            return err;
        }
    }
	#endif

    /* if all keys were distributed, pairing is done */
    if (!smp.local_dist && !smp.remote_dist)
    {
        smp_pairing_complete(conn, 0);
    }

    return 0;
}

static uint8_t smp_ident_info(struct bt_conn *conn, simple_buf_t *buf)
{
    LOG_DBG("smp ident info\n");

	if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
    {
        struct bt_smp_ident_info *req = (void *)buf->data;
        struct bt_keys *keys;

        keys = bt_keys_get_type(BT_KEYS_IRK, conn->id, &conn->le.dst);
        if (!keys)
        {
            LOG_ERR("Unable to get IRK\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        memcpy(keys->irk.val, req->irk, 16);
    }

    WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_IDENT_ADDR_INFO, 1);
    return 0;
}

static uint8_t smp_ident_addr_info(struct bt_conn *conn, simple_buf_t *buf)
{
    struct bt_smp_ident_addr_info *req = (void *)buf->data;

    smp.remote_dist &= ~BT_SMP_DIST_ID_KEY;

    if (!bt_addr_le_is_identity(&req->addr))
    {
		LOG_ERR("Invalid identity\n");
        return BT_SMP_ERR_INVALID_PARAMS;
    }

    if (!bt_addr_le_eq(&conn->le.dst, &req->addr))
    {
        struct bt_keys *keys;
		keys = bt_keys_find_addr(conn->id, &req->addr);

        if (keys)
        {
            if (!update_keys_check(conn, keys))
            {
                return BT_SMP_ERR_UNSPECIFIED;
            }

            bt_keys_clear(keys); //TODO: Not fully implemented yet
        }
    }

	if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
    {
        const bt_addr_le_t *dst;
        struct bt_keys *keys;

        keys = bt_keys_get_type(BT_KEYS_IRK, conn->id, &conn->le.dst);
        if (!keys)
        {
            LOG_ERR("Unable to get IRK\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        /*
         * We can't use conn->dst here as this might already contain
         * identity address known from previous pairing. Since all keys
         * are cleared on re-pairing we wouldn't store IRK distributed
         * in new pairing.
         */
        if (conn->role == BT_HCI_ROLE_CENTRAL)
        {
            dst = &conn->le.resp_addr;
        }
        else
        {
            dst = &conn->le.init_addr;
        }

        if (bt_addr_le_is_rpa(dst))
        {
            /* always update last use RPA */
            bt_addr_copy(&keys->irk.rpa, &dst->a);

            /*
             * Update connection address and notify about identity
             * resolved only if connection wasn't already reported
             * with identity address. This may happen if IRK was
             * present before ie. due to re-pairing.
             */
            if (!bt_addr_le_is_identity(&conn->le.dst))
            {
                bt_addr_le_copy(&keys->addr, &req->addr);
                bt_addr_le_copy(&conn->le.dst, &req->addr);

                // bt_conn_identity_resolved(conn); //TODO: Not implemented in conn.c yet
            }
        }

        // err = smp_id_add_replace(smp, keys); //TODO1: Not implemented yet
        // if (err)
        // {
        //     return err;
        // }
    }

    if (smp.remote_dist & BT_SMP_DIST_SIGN_KEY)
    {
		WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_SIGNING_INFO, 1);
    }

	#if defined (CONFIG_BT_CENTRAL)
    if (conn->role == BT_HCI_ROLE_CENTRAL && !smp.remote_dist)
    {
        uint8_t err = bt_smp_distribute_keys(conn);
        {
            return err;
        }
    }
	#endif

    /* if all keys were distributed, pairing is done */
    if (!smp.local_dist && !smp.remote_dist)
    {
        smp_pairing_complete(conn, 0);
    }

    return 0;
}


#if defined(CONFIG_BT_SIGNING)
static uint8_t smp_signing_info(struct bt_conn *conn, simple_buf_t *buf)
{
    LOG_DBG("smp_signing_info\n");

    if ((smp.flags & (BIT(SMP_FLAG_BOND))) != 0)
    {
        struct bt_smp_signing_info *req = (void *)buf->data;
        struct bt_keys *keys;

        keys = bt_keys_get_type(BT_KEYS_REMOTE_CSRK, conn->id, &conn->le.dst);
        if (!keys)
        {
            LOG_ERR("Unable to get keys\n");
            return BT_SMP_ERR_UNSPECIFIED;
        }

        memcpy(keys->remote_csrk.val, req->csrk, sizeof(keys->remote_csrk.val));
    }

    smp.remote_dist &= ~BT_SMP_DIST_SIGN_KEY;

	#if defined (CONFIG_BT_CENTRAL)
    if (CONFIG_BT_CENTRAL && conn->role == BT_HCI_ROLE_CENTRAL && !smp.remote_dist)
    {
        uint8_t err = bt_smp_distribute_keys(conn);
        if (err)
        {
            return err;
        }
    }
	#endif

    /* if all keys were distributed, pairing is done */
    if (!smp.local_dist && !smp.remote_dist)
    {
        smp_pairing_complete(conn, 0);
    }

    return 0;
}
#else
static uint8_t smp_signing_info(struct bt_conn *conn, simple_buf_t *buf)
{
    return BT_SMP_ERR_CMD_NOTSUPP;
}
#endif /* CONFIG_BT_SIGNING */

#if defined(CONFIG_BT_PERIPHERAL)
static uint8_t smp_security_request(struct bt_conn *conn, simple_buf_t *buf)
{
    return BT_SMP_ERR_CMD_NOTSUPP;
}
#endif /* CONFIG_BT_PERIPHERAL */

#if defined (CONFIG_BT_ECC)
static bool update_debug_keys_check(struct bt_conn *conn)
{

    if (!conn->le.keys)
    {
        conn->le.keys = bt_keys_get_addr(conn->id, &conn->le.dst);
    }

    if (!conn->le.keys || !(conn->le.keys->keys & (BT_KEYS_LTK_P256 | BT_KEYS_LTK)))
    {
        return true;
    }

    if (conn->le.keys->flags & BT_KEYS_DEBUG)
    {
        return true;
    }

    return false;
}

static uint8_t sc_send_public_key(struct bt_conn *conn)
{
    LOG_DBG("sc_send_public_key\n");
    struct bt_smp_public_key *req;
    simple_buf_t *req_buf;

    req_buf = smp_create_pdu(BT_SMP_CMD_PUBLIC_KEY, sizeof(*req));
    if (!req_buf)
    {
        return BT_SMP_ERR_UNSPECIFIED;
    }

    req = simple_buf_add(req_buf, sizeof(*req));

    memcpy(req->x, sc_public_key, sizeof(req->x));
    memcpy(req->y, &sc_public_key[32], sizeof(req->y));

    smp_send(conn, req_buf);

    #if defined (CONFIG_BT_USE_DEBUG_KEYS)
    WRITE_BIT(smp.flags, SMP_FLAG_SC_DEBUG_KEY, 1);
    #endif

    return 0;
}

static uint8_t display_passkey(struct bt_conn *conn)
{
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;

    #if defined (CONFIG_BT_FIXED_PASSKEY)
    if (fixed_passkey != BT_PASSKEY_INVALID)
    {
        smp.passkey = fixed_passkey;
    }
    else {
        if (bt_hci_le_rand(&smp.passkey, sizeof(smp.passkey)))
        {
            return BT_SMP_ERR_UNSPECIFIED;
        }

        smp.passkey %= 1000000;
    }
    #else
    {
        if (bt_hci_le_rand(&smp.passkey, sizeof(smp.passkey)))
        {
            return BT_SMP_ERR_UNSPECIFIED;
        }

        smp.passkey %= 1000000;
    }
    #endif

    smp.passkey_round = 0U;

    if (smp_auth_cb && smp_auth_cb->passkey_display)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DISPLAY, 1);
        smp_auth_cb->passkey_display(conn, smp.passkey);
    }

    smp.passkey = sys_cpu_to_le32(smp.passkey);

    return 0;
}

static uint8_t sc_smp_send_dhkey_check(struct bt_conn *conn, const uint8_t *e)
{
	struct bt_smp_dhkey_check *req;
	simple_buf_t *buf;

	LOG_DBG("sc smp send dhkey check\n");

	buf = smp_create_pdu(BT_SMP_CMD_DHKEY_CHECK, sizeof(*req));
	if (!buf) {
		return BT_SMP_ERR_UNSPECIFIED;
	}

	req = simple_buf_add(buf, sizeof(*req));
	memcpy(req->e, e, sizeof(req->e));

	smp_send(conn, buf);

	return 0;
}

#if defined(CONFIG_BT_PERIPHERAL)
static uint8_t compute_and_check_and_send_periph_dhcheck(struct bt_conn *conn)
{
    LOG_DBG("compute and check and send periph dhcheck\n");
    uint8_t re[16], e[16], r[16];
    uint8_t err;

    (void)memset(r, 0, sizeof(r));

    switch (smp.method)
    {
    case JUST_WORKS:
    case PASSKEY_CONFIRM:
        break;
    case PASSKEY_DISPLAY:
    case PASSKEY_INPUT:
        memcpy(r, &smp.passkey, sizeof(smp.passkey));
        break;
    //Currently remove unsupported LE_SC_OOB method
    default:
        LOG_ERR("Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }

    /* calculate LTK and mackey */
    if (bt_crypto_f5(smp.dhkey, smp.rrnd, smp.prnd, &conn->le.init_addr,
                        &conn->le.resp_addr, smp.mackey, smp.tk))
    {
        LOG_ERR("Calculate LTK failed\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    /* calculate local DHKey check */
    if (bt_crypto_f6(smp.mackey, smp.prnd, smp.rrnd, r, &smp.prsp[1],
                        &conn->le.resp_addr, &conn->le.init_addr, e))
    {
        LOG_ERR("Calculate local DHKey check failed\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    /* calculate remote DHKey check */
    if (bt_crypto_f6(smp.mackey, smp.rrnd, smp.prnd, r, &smp.preq[1],
                        &conn->le.init_addr, &conn->le.resp_addr, re))
    {
        LOG_ERR("Calculate remote DHKey check failed\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    /* compare received E with calculated remote */
    if (memcmp(smp.e, re, 16))
    {
        LOG_ERR("DHKey did not match\n");
        return BT_SMP_ERR_DHKEY_CHECK_FAILED;
    }

    /* send local e */
    err = sc_smp_send_dhkey_check(conn, e);
    if (err)
    {
        return err;
    }

    WRITE_BIT(smp.flags, SMP_FLAG_ENC_PENDING, 1);
    return 0;
}
#endif /* CONFIG_BT_PERIPHERAL */

static uint8_t smp_dhkey_ready(struct bt_conn *conn, const uint8_t *dhkey)
{
    LOG_DBG("smp dhkey ready\n");
    if (!dhkey)
    {
        return BT_SMP_ERR_DHKEY_CHECK_FAILED;
    }

    WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_PENDING, 0);
    memcpy(smp.dhkey, dhkey, BT_DH_KEY_LEN);

    /* wait for user passkey confirmation */
    if (((smp.flags & (BIT(SMP_FLAG_USER))) != 0))
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_SEND, 1);
        return 0;
    }

    /* wait for remote DHKey Check */
    if (((smp.flags & (BIT(SMP_FLAG_DHCHECK_WAIT))) != 0))
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_SEND, 1);
        return 0;
    }

    if (((smp.flags & (BIT(SMP_FLAG_DHKEY_SEND))) != 0))
    {
        #if defined(CONFIG_BT_PERIPHERAL)
        return compute_and_check_and_send_periph_dhcheck(conn);
        #endif /* CONFIG_BT_PERIPHERAL */
    }

    return 0;
}

static void bt_smp_dhkey_ready(const uint8_t *dhkey);
static uint8_t smp_dhkey_generate(struct bt_conn *conn)
{
    int err;

    WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_GEN, 1);
    err = bt_dh_key_gen(smp.pkey, bt_smp_dhkey_ready);

    if (err)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_GEN, 0);

        LOG_ERR("Failed to generate DHKey\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    return 0;
}

static void bt_smp_dhkey_ready(const uint8_t *dhkey)
{
    LOG_DBG("%p", dhkey);
    int err;

    if ((smp.flags & (BIT(SMP_FLAG_DHKEY_GEN))) != 0)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_GEN, 0);
        err = smp_dhkey_ready(smp.conn, dhkey);
        if (err)
        {
            smp_error(smp.conn, (uint8_t)err);
        }
    }

    err = 0;
    if ((smp.flags & (BIT(SMP_FLAG_DHKEY_PENDING))) != 0)
    {
        err = smp_dhkey_generate(smp.conn);
        if (err)
        {
            smp_error(smp.conn, err);
        }
    }
}

static uint8_t generate_dhkey(struct bt_conn *conn)
{
    LOG_DBG("generate dhkey\n");
    #if defined (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    if (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    {
        return BT_SMP_ERR_UNSPECIFIED;
    }
    #endif

    WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_PENDING, 1);

    if ((smp.flags & (BIT(SMP_FLAG_DHKEY_GEN))) == 0)
    {
        LOG_DBG("generate dhkey11\n");
        return smp_dhkey_generate(conn);
    }

    return 0;
}

#if defined(CONFIG_BT_PERIPHERAL)
static uint8_t smp_public_key_periph(struct bt_conn *conn)
{
    LOG_DBG("smp public key periph\n");
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;
    uint8_t err;

    if ((smp.flags & (BIT(SMP_FLAG_SC_DEBUG_KEY))) == 0 &&
        memcmp(smp.pkey, sc_public_key, BT_PUB_KEY_COORD_LEN) == 0)
    {
        /* Deny public key with identitcal X coordinate unless it is the
         * debug public key.
         */
        LOG_WRN("Remote public key rejected\n");
        return BT_SMP_ERR_UNSPECIFIED;
    }

    err = sc_send_public_key(conn);
    if (err)
    {
        return err;
    }

    switch (smp.method)
    {
    case PASSKEY_CONFIRM:
    case JUST_WORKS:
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);

        err = smp_send_pairing_confirm(conn);
        if (err)
        {
            return err;
        }
        break;
    case PASSKEY_DISPLAY:
        err = display_passkey(conn);
        if (err)
        {
            return err;
        }

        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_CONFIRM, 1);
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_KEYPRESS_NOTIFY, 1);
        break;
    case PASSKEY_INPUT:
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_CONFIRM, 1);
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_KEYPRESS_NOTIFY, 1);
        WRITE_BIT(smp.flags, SMP_FLAG_USER, 1);
        smp_auth_cb->passkey_entry(conn);
        break;
    case LE_SC_OOB:
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
        break;
    default:
        LOG_ERR("Unknown pairing method (%u)", smp.method);
        return BT_SMP_ERR_UNSPECIFIED;
    }

    return generate_dhkey(conn);
}
#endif /* CONFIG_BT_PERIPHERAL */

static uint8_t smp_public_key(struct bt_conn *conn, simple_buf_t *buf)
{
    const struct bt_conn_auth_cb *smp_auth_cb = bt_auth;
    struct bt_smp_public_key *req = (void *)buf->data;
    uint8_t err;

    LOG_DBG("smp public key\n");

    memcpy(smp.pkey, req->x, BT_PUB_KEY_COORD_LEN);
    memcpy(&smp.pkey[BT_PUB_KEY_COORD_LEN], req->y, BT_PUB_KEY_COORD_LEN);

    /* mark key as debug if remote is using it */
    if (bt_pub_key_is_debug(smp.pkey))
    {
        LOG_INF("Remote is using Debug Public key\n");
        WRITE_BIT(smp.flags, SMP_FLAG_SC_DEBUG_KEY, 1);

        /* Don't allow a bond established without debug key to be
         * updated using LTK generated from debug key.
         */
        if (!update_debug_keys_check(conn))
        {
            return BT_SMP_ERR_AUTH_REQUIREMENTS;
        }
    }

    #if defined(CONFIG_BT_PERIPHERAL)
    if (!sc_public_key)
    {
        LOG_DBG("Public Key not ready yet\n");
        WRITE_BIT(smp.flags, SMP_FLAG_PKEY_SEND, 1);

        return 0;
    }

    err = smp_public_key_periph(conn);
    if (err)
    {
        return err;
    }
    #endif /* CONFIG_BT_PERIPHERAL */

    return 0;
}

static uint8_t smp_dhkey_check(struct bt_conn *conn, simple_buf_t *buf)
{
    struct bt_smp_dhkey_check *req = (void *)buf->data;

    LOG_DBG("smp_dhkey_check\n");

    #if defined(CONFIG_BT_PERIPHERAL)
    if (conn->role == BT_HCI_ROLE_PERIPHERAL)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHCHECK_WAIT, 0);
        memcpy(smp.e, req->e, sizeof(smp.e));

        /* wait for DHKey being generated */
        if (((smp.flags & (BIT(SMP_FLAG_DHKEY_PENDING))) != 0))
        {
            WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_SEND, 1);
            return 0;
        }

        /* waiting for user to confirm passkey */
        if (((smp.flags & (BIT(SMP_FLAG_USER))) != 0))
        {
            WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_SEND, 1);
            return 0;
        }

        return compute_and_check_and_send_periph_dhcheck(conn);
    }
    #endif /* CONFIG_BT_PERIPHERAL */

    return 0;
}
#endif

#if !defined(CONFIG_BT_PASSKEY_KEYPRESS)
static uint8_t smp_keypress_notif(struct bt_conn *conn, simple_buf_t *buf)
{
    LOG_DBG("smp keypress notif\n");

    /* Ignore packets until keypress notifications are fully supported. */
    WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_KEYPRESS_NOTIFY, 1);
    return 0;
}
#endif

static const struct {
	uint8_t  (*func)(struct bt_conn *conn, simple_buf_t *buf);
	uint8_t  expect_len;
} handlers[] = {
	{ }, /* No op-code defined for 0x00 */
	{ smp_pairing_req,         sizeof(struct bt_smp_pairing) },
	{ smp_pairing_rsp,         sizeof(struct bt_smp_pairing) },
	{ smp_pairing_confirm,     sizeof(struct bt_smp_pairing_confirm) },
	{ smp_pairing_random,      sizeof(struct bt_smp_pairing_random) },
	{ smp_pairing_failed,      sizeof(struct bt_smp_pairing_fail) },
	{ smp_encrypt_info,        sizeof(struct bt_smp_encrypt_info) },
	{ smp_central_ident,       sizeof(struct bt_smp_central_ident) },
	{ smp_ident_info,          sizeof(struct bt_smp_ident_info) },
	{ smp_ident_addr_info,     sizeof(struct bt_smp_ident_addr_info) },
	{ smp_signing_info,        sizeof(struct bt_smp_signing_info) },
	{ smp_security_request,    sizeof(struct bt_smp_security_request) },
    #if defined (CONFIG_BT_ECC)
	{ smp_public_key,          sizeof(struct bt_smp_public_key) },
	{ smp_dhkey_check,         sizeof(struct bt_smp_dhkey_check) },
    #endif
	{ smp_keypress_notif,      sizeof(struct bt_smp_keypress_notif) },
};

int bt_smp_recv(struct bt_conn *conn, simple_buf_t *buf)
{
    struct bt_smp_hdr *hdr;
    uint8_t err;

    if (buf->len < sizeof(*hdr))
    {
        LOG_ERR("Too small SMP PDU received\n");
        return 0;
    }

    hdr = simple_buf_pull_mem(buf, sizeof(*hdr));
    LOG_DBG("smp recv code 0x%02x len %u", hdr->code, buf->len);

    if (hdr->code == 1 && conn->le.keys)
    {//has paried record on local, but master start re-pairing
        conn->le.keys->id = 0xFF;
        conn->le.keys = NULL;
        bt_addr_le_copy(&conn->le.dst, &conn->le.peer);
    }

    /*
     * If SMP timeout occurred "no further SMP commands shall be sent over
     * the L2CAP Security Manager Channel. A new SM procedure shall only be
     * performed when a new physical link has been established."
     */
	if ((smp.flags & (BIT(SMP_FLAG_TIMEOUT))) != 0)
    {
        LOG_WRN("SMP command (code 0x%02x) received after timeout\n", hdr->code);
        return 0;
    }

    /*
     * Bluetooth Core Specification Version 5.2, Vol 3, Part H, page 1667:
     * If a packet is received with a Code that is reserved for future use
     * it shall be ignored.
     */
    if (hdr->code >= ARRAY_SIZE(handlers))
    {
        LOG_WRN("Received reserved SMP code 0x%02x\n", hdr->code);
        return 0;
    }

    if (!handlers[hdr->code].func)
    {
        LOG_WRN("Unhandled SMP code 0x%02x\n", hdr->code);
        smp_error(conn, BT_SMP_ERR_CMD_NOTSUPP);
        return 0;
    }

	if ((smp.allowed_cmds & (BIT(hdr->code))) == 0) {
		LOG_WRN("Unexpected SMP code 0x%02x\n", hdr->code);
        /* Do not send errors outside of pairing procedure. */
        if ((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0)
        {
            smp_error(conn, BT_SMP_ERR_UNSPECIFIED);
        }
        return 0;
	}
	else {
		WRITE_BIT(smp.allowed_cmds, hdr->code, 0); //to clear the bit
	}

    if (buf->len != handlers[hdr->code].expect_len)
    {
        LOG_ERR("Invalid len %u for code 0x%02x\n", buf->len, hdr->code);
        smp_error(conn, BT_SMP_ERR_INVALID_PARAMS);
        return 0;
    }

    err = handlers[hdr->code].func(conn, buf);
    if (err)
    {
        smp_error(conn, err);
    }

    return 0;
}



#if !defined (CONFIG_BT_SMP_SC_PAIR_ONLY)
static void legacy_user_tk_entry(struct bt_conn *conn)
{
	if ((smp.flags & (BIT(SMP_FLAG_CFM_DELAYED))) == 0) {
		return;
	}
    WRITE_BIT(smp.flags, SMP_FLAG_CFM_DELAYED, 0);

	/* if confirm failed ie. due to invalid passkey, cancel pairing */
	if (legacy_pairing_confirm(conn)) {
		smp_error(conn, BT_SMP_ERR_PASSKEY_ENTRY_FAILED);
		return;
	}

    #if defined (CONFIG_BT_PERIPHERAL)
    WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
    #endif
}

static void legacy_passkey_entry(struct bt_conn *conn, unsigned int passkey)
{
	passkey = sys_cpu_to_le32(passkey);
	memcpy(smp.tk, &passkey, sizeof(passkey));

	legacy_user_tk_entry(conn);
}
#endif

int bt_smp_auth_passkey_entry(struct bt_conn *conn, unsigned int passkey)
{
    LOG_DBG("Get passkey %u", passkey);
	uint8_t err;

    if ((smp.flags & (BIT(SMP_FLAG_USER))) == 0)
    {
        return -EINVAL;
    }
    WRITE_BIT(smp.flags, SMP_FLAG_USER, 0);

#if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
	if ((smp.flags & (BIT(SMP_FLAG_SC))) == 0)
    {
		legacy_passkey_entry(conn, passkey);
		return 0;
	}
#endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

	smp.passkey = sys_cpu_to_le32(passkey);


    #if defined (CONFIG_BT_PERIPHERAL)
    if ((smp.flags & (BIT(SMP_FLAG_CFM_DELAYED))) != 0) {
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_PAIRING_RANDOM, 1);
		err = smp_send_pairing_confirm(conn);
		if (err) {
			smp_error(conn, BT_SMP_ERR_PASSKEY_ENTRY_FAILED);
			return 0;
		}
	}
    #endif

	return 0;
}

int bt_smp_auth_cancel(struct bt_conn *conn)
{
    if ((smp.flags & (BIT(SMP_FLAG_USER))) == 0)
    {
		return -EINVAL;
	}
    WRITE_BIT(smp.flags, SMP_FLAG_USER, 0);

	LOG_DBG("bt smp auth cancel\n");

	switch (smp.method) {
	case PASSKEY_INPUT:
	case PASSKEY_DISPLAY:
		return smp_error(conn, BT_SMP_ERR_PASSKEY_ENTRY_FAILED);
	case PASSKEY_CONFIRM:
		return smp_error(conn, BT_SMP_ERR_CONFIRM_FAILED);
	case LE_SC_OOB:
	case LEGACY_OOB:
		return smp_error(conn, BT_SMP_ERR_OOB_NOT_AVAIL);
	case JUST_WORKS:
		return smp_error(conn, BT_SMP_ERR_UNSPECIFIED);
	default:
		LOG_ERR("Unknown pairing method (%u)", smp.method);
		return 0;
	}
}

#if defined (CONFIG_BT_ECC)
int bt_smp_auth_passkey_confirm(struct bt_conn *conn)
{
	if ((smp.flags & (BIT(SMP_FLAG_USER))) == 0)
    {
        return -EINVAL;
    }
    WRITE_BIT(smp.flags, SMP_FLAG_USER, 0);

    /* wait for DHKey being generated */
    if ((smp.flags & (BIT(SMP_FLAG_DHKEY_PENDING))) != 0)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_SEND, 1);
		return 0;
    }

	/* wait for remote DHKey Check */
    if ((smp.flags & (BIT(SMP_FLAG_DHCHECK_WAIT))) != 0)
    {
        WRITE_BIT(smp.flags, SMP_FLAG_DHKEY_SEND, 1);
		return 0;
    }

    if ((smp.flags & (BIT(SMP_FLAG_DHKEY_SEND))) != 0)
    {
		uint8_t err;
#if defined(CONFIG_BT_PERIPHERAL)
		err = compute_and_check_and_send_periph_dhcheck(conn);
		if (err) {
			smp_error(conn, err);
		}
#endif /* CONFIG_BT_PERIPHERAL */
	}

	return 0;
}
#endif

bool bt_smp_check_is_bonded(struct bt_conn *conn)
{
    bool is_bonded;

    smp_keys_find(conn);

    is_bonded = (conn->le.keys != NULL);

    if (is_bonded)
    {
        conn->le.keys->id = 0xFF;
        conn->le.keys     = NULL;
    }

    return is_bonded;
}

bool bt_smp_request_ltk(struct bt_conn *conn, uint64_t rand, uint16_t ediv, uint8_t *ltk)
{
    uint8_t enc_size;
    if (!conn)
    {
        return false;
    }

    /*
     * Both legacy STK and LE SC LTK have rand and ediv equal to zero.
     * If pairing is in progress use the TK for encryption.
     */
    if (ediv == 0U && rand == 0U && ((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0) &&
        ((smp.flags & (BIT(SMP_FLAG_ENC_PENDING))) != 0))
    {
        enc_size = get_encryption_key_size(conn);

        /*
         * We keep both legacy STK and LE SC LTK in TK.
         * Also use only enc_size bytes of key for encryption.
         */
        memcpy(ltk, smp.tk, enc_size);
        if (enc_size < BT_SMP_MAX_ENC_KEY_SIZE)
        {
            (void)memset(ltk + enc_size, 0, BT_SMP_MAX_ENC_KEY_SIZE - enc_size);
        }

        WRITE_BIT(smp.flags, SMP_FLAG_ENC_PENDING, 1);
        return true;
    }

    smp_keys_find(conn);

    #if !defined(CONFIG_BT_SMP_SC_PAIR_ONLY)
    if (conn->le.keys && (conn->le.keys->keys & BT_KEYS_PERIPH_LTK) &&
        !memcmp(conn->le.keys->periph_ltk.rand, &rand, 8) &&
        !memcmp(conn->le.keys->periph_ltk.ediv, &ediv, 2))
    {
        enc_size = conn->le.keys->enc_size;

        memcpy(ltk, conn->le.keys->periph_ltk.val, enc_size);
        if (enc_size < BT_SMP_MAX_ENC_KEY_SIZE)
        {
            (void)memset(ltk + enc_size, 0, BT_SMP_MAX_ENC_KEY_SIZE - enc_size);
        }

        WRITE_BIT(smp.flags, SMP_FLAG_ENC_PENDING, 1);
        return true;
    }
    #endif /* !CONFIG_BT_SMP_SC_PAIR_ONLY */

    if (((smp.flags & (BIT(SMP_FLAG_SEC_REQ))) != 0))
    {
        /* Notify higher level that security failed if security was
         * initiated by peripheral.
         */
        bt_conn_security_changed(conn, BT_ERR_PIN_OR_KEY_MISSING,
                                 BT_SECURITY_ERR_PIN_OR_KEY_MISSING);
    }

    smp_reset(conn);
    return false;
}

void bt_smp_update_keys(struct bt_conn *conn)
{
    if (!conn)
    {
        return;
    }

    if (((smp.flags & (BIT(SMP_FLAG_PAIRING))) == 0))
    {
        return;
    }

    /*
     * If link was successfully encrypted cleanup old keys as from now on
     * only keys distributed in this pairing or LTK from LE SC will be used.
     */
    if (conn->le.keys)
    {
        bt_keys_clear(conn->le.keys);
    }

    conn->le.keys = bt_keys_get_addr(conn->id, &conn->le.dst);
    if (!conn->le.keys)
    {
        LOG_ERR("Unable to get keys\n");
        smp_error(conn, BT_SMP_ERR_UNSPECIFIED);
        return;
    }

    /* mark keys as debug */
    if (((smp.flags & (BIT(SMP_FLAG_SC_DEBUG_KEY))) != 0))
    {
        conn->le.keys->flags |= BT_KEYS_DEBUG;
    }

    /*
     * store key type deducted from pairing method used
     * it is important to store it since type is used to determine
     * security level upon encryption
     */
    switch (smp.method)
    {
    case LE_SC_OOB:
    case LEGACY_OOB:
        conn->le.keys->flags |= BT_KEYS_OOB;
        /* fallthrough */
    case PASSKEY_DISPLAY:
    case PASSKEY_INPUT:
    case PASSKEY_CONFIRM:
        conn->le.keys->flags |= BT_KEYS_AUTHENTICATED;
        break;
    case JUST_WORKS:
    default:
        /* unauthenticated key, clear it */
        conn->le.keys->flags &= ~BT_KEYS_OOB;
        conn->le.keys->flags &= ~BT_KEYS_AUTHENTICATED;
        break;
    }

    conn->le.keys->enc_size = get_encryption_key_size(conn);

    /*
     * Store LTK if LE SC is used, this is safe since LE SC is mutually
     * exclusive with legacy pairing. Other keys are added on keys
     * distribution.
     */
    if (((smp.flags & (BIT(SMP_FLAG_SC))) != 0))
    {
        conn->le.keys->flags |= BT_KEYS_SC;

        if (((smp.flags & (BIT(SMP_FLAG_BOND))) != 0))
        {
            bt_keys_add_type(conn->le.keys, BT_KEYS_LTK_P256);
            memcpy(conn->le.keys->ltk.val, smp.tk, sizeof(conn->le.keys->ltk.val));
            (void)memset(conn->le.keys->ltk.rand, 0, sizeof(conn->le.keys->ltk.rand));
            (void)memset(conn->le.keys->ltk.ediv, 0, sizeof(conn->le.keys->ltk.ediv));
        }
        #if defined (CONFIG_BT_LOG_SNIFFER_INFO)
        else
        {
            uint8_t ltk[16];

            sys_memcpy_swap(ltk, smp.tk, conn->le.keys->enc_size);
            LOG_INF("SC LTK: 0x%s (No bonding)", bt_hex(ltk, conn->le.keys->enc_size));
        }
        #endif
    }
    else
    {
        conn->le.keys->flags &= ~BT_KEYS_SC;
    }
}

void bt_smp_encrypt_change(struct bt_conn *conn, uint8_t hci_status)
{
    LOG_DBG("conn handle %u, id %d, type %d, role %d, encrypt 0x%02x hci status 0x%02x\n",
                conn->handle, conn->id, conn->type, conn->role, conn->encrypt, hci_status);

    if ((smp.flags & (BIT(SMP_FLAG_ENC_PENDING))) == 0)
    {
        /* We were not waiting for encryption procedure.
         * This happens when encrypt change is called to notify that
         * security has failed before starting encryption.
         */
        return;
    }

    if (hci_status)
    {
        if ((smp.flags & (BIT(SMP_FLAG_PAIRING))) != 0)
        {
            uint8_t smp_err = smp_err_get(bt_security_err_get(hci_status));

            /* Fail as if it happened during key distribution */
            WRITE_BIT(smp.flags, SMP_FLAG_KEYS_DISTR, 1);
            smp_pairing_complete(conn, smp_err);
        }

        return;
    }

    if (!conn->encrypt)
    {
        return;
    }

    /* We were waiting for encryption but with no pairing in progress.
     * This can happen if paired peripheral sent Security Request and we
     * enabled encryption.
     */
    if ((smp.flags & (BIT(SMP_FLAG_PAIRING))) == 0)
    {
        smp_reset(conn);
        return;
    }

    if (smp.remote_dist & BT_SMP_DIST_ENC_KEY)
    {
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_ENCRYPT_INFO, 1);
    }
    else if (smp.remote_dist & BT_SMP_DIST_ID_KEY)
    {
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_IDENT_INFO, 1);
    }
    else if (smp.remote_dist & BT_SMP_DIST_SIGN_KEY)
    {
        WRITE_BIT(smp.allowed_cmds, BT_SMP_CMD_SIGNING_INFO, 1);
    }

    WRITE_BIT(smp.flags, SMP_FLAG_KEYS_DISTR, 1);

    if (bt_smp_distribute_keys(conn))
    {
        return;
    }

    /* if all keys were distributed, pairing is done */
    if (!smp.local_dist && !smp.remote_dist)
    {
        smp_pairing_complete(conn, 0);
    }
}

#if defined (CONFIG_BT_ECC)
static void bt_smp_pkey_ready(const uint8_t *pkey)
{
    LOG_DBG("bt smp pkey ready\n");

    sc_public_key = pkey;

    if (!pkey)
    {
        LOG_WRN("Public key not available\n");
        return;
    }

    if ((smp.flags & (BIT(SMP_FLAG_PKEY_SEND))) == 0)
    {
        return;
    }

    #if defined(CONFIG_BT_PERIPHERAL)
    int err = smp_public_key_periph(smp.conn);
    if (err)
    {
        smp_error(smp.conn, err);
    }
    #endif /* CONFIG_BT_PERIPHERAL */
}


int bt_smp_init(void)
{
    LOG_DBG("bt smp init\n");

    static struct bt_pub_key_cb pub_key_cb = {
            .func = bt_smp_pkey_ready,
    };

    sc_supported = le_sc_supported();

    #if defined (CONFIG_BT_SMP_SC_PAIR_ONLY)
    if (CONFIG_BT_SMP_SC_PAIR_ONLY && !sc_supported)
    {
        LOG_ERR("SC Pair Only Mode selected but LE SC not supported\n");
        return -ENOENT;
    }
    #endif

    #if defined (CONFIG_BT_SMP_USB_HCI_CTLR_WORKAROUND)
    if (CONFIG_BT_SMP_USB_HCI_CTLR_WORKAROUND)
    {
        LOG_WRN("BT_SMP_USB_HCI_CTLR_WORKAROUND is enabled, which "
                "exposes a security vulnerability!\n");
    }
    #endif

    LOG_DBG("LE SC %s", sc_supported ? "enabled" : "disabled\n");

    #if !defined (CONFIG_BT_SMP_OOB_LEGACY_PAIR_ONLY)
    {
        bt_pub_key_gen(&pub_key_cb);
    }
    #endif

    return 0;
}
#endif
#endif