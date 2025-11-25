#ifndef __SMP_H__
#define __SMP_H__

#include "ts800x_config.h"
#include "base\bt_common.h"

#include "utils\simple_buf.h"
#include "utils\slist.h"

#include "common\addr.h"
#include "host\conn.h"
#include "ecc.h"
#include "keys.h"

struct bt_smp_hdr {
	uint8_t  code;
} __packed;

#define BT_SMP_ERR_SUCCESS                      0x00
#define BT_SMP_ERR_PASSKEY_ENTRY_FAILED			0x01
#define BT_SMP_ERR_OOB_NOT_AVAIL				0x02
#define BT_SMP_ERR_AUTH_REQUIREMENTS			0x03
#define BT_SMP_ERR_CONFIRM_FAILED				0x04
#define BT_SMP_ERR_PAIRING_NOTSUPP				0x05
#define BT_SMP_ERR_ENC_KEY_SIZE					0x06
#define BT_SMP_ERR_CMD_NOTSUPP					0x07
#define BT_SMP_ERR_UNSPECIFIED					0x08
#define BT_SMP_ERR_REPEATED_ATTEMPTS			0x09
#define BT_SMP_ERR_INVALID_PARAMS				0x0a
#define BT_SMP_ERR_DHKEY_CHECK_FAILED			0x0b
#define BT_SMP_ERR_NUMERIC_COMP_FAILED			0x0c
#define BT_SMP_ERR_BREDR_PAIRING_IN_PROGRESS	0x0d
#define BT_SMP_ERR_CROSS_TRANSP_NOT_ALLOWED		0x0e
#define BT_SMP_ERR_KEY_REJECTED					0x0f

/* IO capabilities. Reserved for future use.(0x05~0xff)*/
#define BT_SMP_IO_DISPLAY_ONLY			0x00	/* Just display key info, need display device required */
#define BT_SMP_IO_DISPLAY_YESNO			0x01	/* Display key and Yes/No entry */
#define BT_SMP_IO_KEYBOARD_ONLY			0x02	/* Just entry key info, need input device required */
#define BT_SMP_IO_NO_INPUT_OUTPUT		0x03	/* No IO capabilities*/
#define BT_SMP_IO_KEYBOARD_DISPLAY		0x04	/* Display and Entry key */

/* OOB data flags. Reserved for future use.(0x02~0xff) */
#define BT_SMP_OOB_DATA_MASK			0x01	/* Enable OOB */
#define BT_SMP_OOB_NOT_PRESENT			0x00	/* Disable OOB */
#define BT_SMP_OOB_PRESENT				0x01	/* Enable OOB */

/* The supported LTK size (range is from 7 to 16) */
#define BT_SMP_MIN_ENC_KEY_SIZE			CONFIG_BT_SMP_MIN_ENC_KEY_SIZE
#define BT_SMP_MAX_ENC_KEY_SIZE			16

/* Security key distribution Flags */
#define BT_SMP_DIST_NULL				0x00	/* No key needs to be distributed */
#define BT_SMP_DIST_ENC_KEY				0x01	/* Distribute encryption key(LTK) and master identification info, bit0 */
#define BT_SMP_DIST_ID_KEY				0x02	/* Distribute identity key(IRK) and address info, bit1 */
#define BT_SMP_DIST_SIGN_KEY			0x04	/* Distribute sign key(CSRK), bit2 */
#define BT_SMP_DIST_LINK_KEY			0x08	/* Distribute link key, bit3 */
#define BT_SMP_DIST_MASK				0x0f	/* Reserved for futrue use, bit4~7 */

/* Security auth flags */
#define BT_SMP_AUTH_NONE				0x00	/* No auth requirement */
#define BT_SMP_AUTH_BONDING				0x01	/* Auth of bond flag, bit0~1 */
#define BT_SMP_AUTH_MITM				0x04	/* Auth of MITM flag, bit2 */
#define BT_SMP_AUTH_SC					0x08	/* Auth of security connection flag, bit3 */
#define BT_SMP_AUTH_KEYPRESS			0x10	/* Auth of key press flag, bit4 */
#define BT_SMP_AUTH_CT2					0x20	/* Auth of key press flag, bit5 */
#define BT_SMP_AUTH_RFU					0xC0	/* Auth of reserved flag, bit6~7 */
#define BT_SMP_AUTH_MASK				0x07
#define BT_SMP_AUTH_MASK_SC				0x0f

/* SMP Command */
#define BT_SMP_CMD_PAIRING_REQ			0x01
#define BT_SMP_CMD_PAIRING_RSP			0x02
struct bt_smp_pairing {
	uint8_t  io_capability;		/* Config the IO capability, the parameter value @ref IO capabilities */
	uint8_t  oob_flag;			/* Config whether OOB is supported, the parameter value of @ref OOB data flags */
	uint8_t  auth_req;			/* Config the auth, the parameter value of @ref Security auth flags */
	uint8_t  max_key_size;		/* Config the supported maximum LTK size (range: 7-16), the parameter value @ref The supported LTK size */
	uint8_t  init_key_dist;		/* Config the initial key distribution, the parameter value of @ref Security key distribution Flags*/
	uint8_t  resp_key_dist;		/* Config the response key distribution, the parameter value of @ref Security key distribution Flags*/
} __packed;

#define BT_SMP_CMD_PAIRING_CONFIRM		0x03
struct bt_smp_pairing_confirm {
	uint8_t  val[16];
} __packed;

#define BT_SMP_CMD_PAIRING_RANDOM		0x04
struct bt_smp_pairing_random {
	uint8_t  val[16];
} __packed;

#define BT_SMP_CMD_PAIRING_FAIL			0x05
struct bt_smp_pairing_fail {
	uint8_t  reason;
} __packed;

#define BT_SMP_CMD_ENCRYPT_INFO			0x06
struct bt_smp_encrypt_info {
	uint8_t  ltk[16];	// Long Term Key
} __packed;

#define BT_SMP_CMD_CENTRAL_IDENT		0x07
struct bt_smp_central_ident {
	uint8_t ediv[2];	// Encrypted Diversifier, in the LE legacy pairing process, it is used to identify LTK distribution
	uint8_t rand[8];	// Random Number, in the LE legacy pairing process, it is used to identify LTK distribution
} __packed;

#define BT_SMP_CMD_IDENT_INFO			0x08
struct bt_smp_ident_info
{
    uint8_t irk[16];	// Identity Resolving Key
} __packed;

#define BT_SMP_CMD_IDENT_ADDR_INFO		0x09
struct bt_smp_ident_addr_info
{
    bt_addr_le_t addr;
} __packed;

#define BT_SMP_CMD_SIGNING_INFO			0x0a
struct bt_smp_signing_info
{
    uint8_t csrk[16];	// Connection Signature Resolving Key
} __packed;

#define BT_SMP_CMD_SECURITY_REQUEST		0x0b
struct bt_smp_security_request {
	uint8_t  auth_req;
} __packed;

#define BT_SMP_CMD_PUBLIC_KEY			0x0c
struct bt_smp_public_key
{
    uint8_t x[32];
    uint8_t y[32];
} __packed;

#define BT_SMP_CMD_DHKEY_CHECK			0x0d
struct bt_smp_dhkey_check
{
    uint8_t e[16];
} __packed;

#define BT_SMP_CMD_KEYPRESS_NOTIFY		0x0e
struct bt_smp_keypress_notif
{
    uint8_t type;
} __packed;

#define SMP_CMD_HANDLE_MAX   			(BT_SMP_CMD_KEYPRESS_NOTIFY)// (0x0E)

int bt_smp_init(void);
void bt_smp_connected(struct bt_conn *conn);
void bt_smp_disconnected(struct bt_conn *conn);
int bt_smp_start_security(struct bt_conn *conn);
bool bt_smp_check_is_bonded(struct bt_conn *conn);
bool bt_smp_request_ltk(struct bt_conn *conn, uint64_t rand, uint16_t ediv, uint8_t *ltk);
void bt_smp_update_keys(struct bt_conn *conn);
void bt_smp_encrypt_change(struct bt_conn *conn, uint8_t hci_status);
int bt_smp_auth_passkey_entry(struct bt_conn *conn, unsigned int passkey);
int bt_smp_auth_cancel(struct bt_conn *conn);
void bt_set_bondable(bool enable);
#if defined (CONFIG_BT_ECC)
int bt_smp_auth_passkey_confirm(struct bt_conn *conn);
#endif

int bt_smp_recv(struct bt_conn *conn, simple_buf_t *buf);

#if defined (CONFIG_BTP_TESTER)
void bt_smp_set_mitm(uint8_t flag);
#endif

#endif