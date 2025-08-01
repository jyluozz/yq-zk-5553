/******************************************************************************
 * @file:   fota_profile.c
 * @author: Techstorm Semi Application Team
 * @brief:  fota_profile source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "roles/ts_ble_slave.h"
#include "fota_profile.h"
#include "sha256.h"
#include "ts800x_flash.h"
#include "log.h"
#include "ts_ble.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
void delay_us(uint32_t us);
/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#define TS_FOTA_SVC_UUID            (0x5453)
#define TS_FOTA_DATA_UUID           (0x5401)
#define TS_FOTA_CTRL_UUID           (0x5400)

#define TS_FOTA_SIGNATURE_CMD_DATA_LENGTH (16)
#define TS_FOTA_DIGEST_CMD_DATA_LENGTH    (16)
#define TS_FOTA_ACK_BUF_LENGTH_MAX        (27)

#define TS_FOTA_STATUS_MASK 0x1
#define TS_FOTA_REBOOT_MASK 0x2
#define TS_FOTA_SETTINGS_ERASE_MASK 0x4

#define TS_FOTA_CHECK_FLAG      0x12345678

//#define TS_FOTA_SIGNATURE_CHECK

#ifdef TS_FOTA_SIGNATURE_CHECK
const uint8_t ts_fota_signature_check[64]={0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
                                           0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,
                                           0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,0x33,
                                           0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44,0x44};
#endif

enum ts_fota_stat
{
    TS_FOTA_IDLE,
    TS_FOTA_BUSY,
    TS_FOTA_STATE_MAX,
};

enum ts_fota_ctrl_type
{
    TS_FOTA_SIGNATURE_CMD,
    TS_FOTA_DIGEST_CMD,
    TS_FOTA_START_REQ,
    TS_FOTA_START_RSP,
    TS_FOTA_NEW_SECTOR_CMD,
    TS_FOTA_INTEGRITY_CHECK_REQ,
    TS_FOTA_INTEGRITY_CHECK_RSP,
    TS_FOTA_FINISH_CMD,
};

enum ts_fota_cfm_status
{
    TS_FOTA_CFM_STATUS_NO_ERROR,
    TS_FOTA_CFM_STATUS_BUSY,
};

enum ts_fota_start_cfm_status
{
    TS_FOTA_REQ_ACCEPTED,
    TS_FOTA_REQ_REJECTED,
};

struct ts_fota_finish_ind
{
    struct ts_fota_image_info *new_image;
    bool integrity_checking_result;
};

struct ts_fota_signature
{
    uint8_t data[64];
};

struct ts_fota_digest
{
    uint8_t data[32];
};

struct ts_fota_image_info
{
    uint32_t base;   //direct flash address, not need to - FLASH BASE ADDR
    uint32_t size;
};

struct ts_fota_param
{
    uint8_t state;
    struct ts_fota_signature signature;
    struct ts_fota_digest digest;
    struct ts_fota_image_info new_image;
    struct ts_fota_finish_ind *finish_ind;
    uint16_t segment_data_max_length;
    uint16_t start_hdl;
    uint16_t current_sector;
    uint16_t cccd_config;
    uint8_t ack[TS_FOTA_ACK_BUF_LENGTH_MAX];
    struct bt_conn * con_hdl;
};

struct ts_fota_signature_cmd
{
    uint8_t idx;
    uint8_t data[TS_FOTA_SIGNATURE_CMD_DATA_LENGTH];
}__attribute__((packed));

struct ts_fota_digest_cmd
{
    uint8_t idx;
    uint8_t data[TS_FOTA_DIGEST_CMD_DATA_LENGTH];
}__attribute__((packed));

struct ts_fota_start_req
{
    uint32_t new_image_base;
    uint32_t new_image_size;
    uint16_t segment_data_max_length;
}__attribute__((packed));

struct ts_fota_start_rsp
{
    uint8_t status;
}__attribute__((packed));

struct ts_fota_new_sector_cmd
{
    uint16_t sector_idx;
}__attribute__((packed));

struct ts_fota_integrity_check_req
{
    uint8_t dummy;
}__attribute__((packed));

struct ts_fota_integrity_check_rsp
{
    uint8_t status;
}__attribute__((packed));

struct ts_fota_finish_cmd
{
    uint32_t status:8,
    fw_copy_size:24;
    uint32_t fw_copy_src_addr;
    uint32_t fw_copy_dst_addr;
    uint32_t boot_addr;
}__attribute__((packed));

struct ts_fota_ctrl
{
    enum ts_fota_ctrl_type type;
    union {
        struct ts_fota_signature_cmd signature;
        struct ts_fota_digest_cmd digest;
        struct ts_fota_start_req start_req;
        struct ts_fota_start_rsp start_rsp;
        struct ts_fota_new_sector_cmd new_sector;
        struct ts_fota_integrity_check_req integrity_check_req;
        struct ts_fota_integrity_check_rsp integrity_check_rsp;
        struct ts_fota_finish_cmd finish;
    }__attribute__((packed)) u;
}__attribute__((packed));

struct ts_fota_data_att
{
    uint8_t segment_id;
    uint8_t data[];
}__attribute__((packed));

struct ts_fota_copy_info
{
    uint32_t fw_copy_src_addr;
    uint32_t fw_copy_dst_addr;
    uint32_t fw_copy_size;
};

struct ts_fota_cfg_info
{
    uint32_t  pending_ota;
    uint32_t  erase_flag;
    uint32_t  boot_addr;
    struct ts_fota_copy_info  cpy_info;
};

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void ts_fota_svc_ccc_writereq_cb(const struct bt_gatt_attr *attr, uint16_t value);
static ssize_t ts_fota_svc_data_rcv_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf,
                       uint16_t len, uint16_t offset, uint8_t flags);
static ssize_t ts_fota_svc_data_send_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                         uint16_t len, uint16_t offset);
static ssize_t ts_fota_svc_ctrl_write_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf,
                       uint16_t len, uint16_t offset, uint8_t flags);

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
/* ota Service Declaration */
BT_GATT_SERVICE_DEFINE(
    ts_fota_svc,        //service name
    BT_GATT_PRIMARY_SERVICE
    (
        BT_UUID_DECLARE_16(TS_FOTA_SVC_UUID)
    ),

    /* DATA Characteristic */
    BT_GATT_CHARACTERISTIC
    (
        BT_UUID_DECLARE_16(TS_FOTA_DATA_UUID),                  /* uuid Characteristic attribute uuid. */
        BT_GATT_CHRC_WRITE_WITHOUT_RESP | BT_GATT_CHRC_READ,    /* Characteristic attribute properties, a bitmap of BT_GATT_CHRC_* macros. */
        BT_GATT_PERM_READ | BT_GATT_PERM_WRITE,                 /* Characteristic Attribute access permissions, a bitmap of @ref bt_gatt_perm values. */
        ts_fota_svc_data_send_cb,                               /* Characteristic Attribute read callback (@ref bt_gatt_attr_read_func_t). */
        ts_fota_svc_data_rcv_cb,                                /* Characteristic Attribute write callback (@ref bt_gatt_attr_write_func_t). */
        NULL                                                    /* Characteristic Attribute user data. */
    ),
    /* CTRL charac */
    BT_GATT_CHARACTERISTIC
    (
        BT_UUID_DECLARE_16(TS_FOTA_CTRL_UUID),
        BT_GATT_CHRC_WRITE | BT_GATT_CHRC_INDICATE,
        BT_GATT_PERM_WRITE,
        NULL,
        ts_fota_svc_ctrl_write_cb,
        NULL
    ),
    BT_GATT_CCC
    (
        #ifdef TS_BLE_V0_2_0
        ts_fota_svc,
        #endif
        ts_fota_svc_ccc_writereq_cb,
        BT_GATT_PERM_READ | BT_GATT_PERM_WRITE
    )
);

static struct ts_fota_param fota_params;

 static bool  tx_enabled;

void ts_ota_tx_enable_set(bool flag)
{
    tx_enabled = flag;
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void ts_fota_svc_AddSvcItems(void)
{
    tsBleSlave_AddSvcToList(&ts_fota_svc);
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
bool ts_fw_signature_check(struct ts_fota_signature *signature)
{
#ifdef TS_FOTA_SIGNATURE_CHECK
    return memcmp(ts_fota_signature_check,signature->data,TC_SHA256_BLOCK_SIZE) ? false : true;
#else
    return true;
#endif
}

static void ts_fota_svc_state_set(uint8_t state)
{
    fota_params.state = state;
}
static uint8_t ts_fota_svc_state_get(void)
{
    return fota_params.state;
}
static void ts_fota_svc_flash_cleanup(void)
{
    uint32_t size = fota_params.new_image.size;
    uint32_t offset = fota_params.new_image.base;
    LOG_I("erase addr:%x,size:%x",offset,size);
    while(size)
    {
        ts800x_Flash_Sector_Erase_Single(offset);
        if(size > TS_FOTAS_SECTOR_SIZE)
        {
            size -= TS_FOTAS_SECTOR_SIZE;
            offset += TS_FOTAS_SECTOR_SIZE;
        }else
        {
            break;
        }
    }
}

static bool ts_fota_svc_digest_check(void)
{
    struct tc_sha256_state_struct sha256;
    uint8_t buf[TC_SHA256_BLOCK_SIZE];       //maybe stack overflow
    uint8_t digest[TC_SHA256_DIGEST_SIZE];   //maybe stack overflow
    tc_sha256_init(&sha256);
    uint32_t size = fota_params.new_image.size;
    uint32_t offset = fota_params.new_image.base;

    while(size)
    {
        uint16_t length;
        if(size > sizeof(buf))
        {
            size -= sizeof(buf);
            length = sizeof(buf);
        }else
        {
            length = size;
            size = 0;
        }
        ts800x_Flash_Read(offset, buf, length);
        tc_sha256_update(&sha256, buf, length);
        offset += length;
    }

    tc_sha256_final(digest, &sha256);
    LOG_HEX(&digest, 32);

    return memcmp(digest,fota_params.digest.data,TC_SHA256_DIGEST_SIZE) ? false : true;
}

static void ts_fota_svc_ccc_writereq_cb(const struct bt_gatt_attr *attr, uint16_t value)
{
    LOG_I("fota ccc write value:%x",value);
    bool ind_enabled = (value == BT_GATT_CCC_INDICATE);
    tx_enabled = ind_enabled;
}

static void ts_fota_svc_indication(struct bt_conn * cn_hdl, uint8_t *data, uint16_t len)
{
    static uint16_t transaction_id = 0;
    static struct bt_gatt_indicate_params params;

    if (!tx_enabled) return;
   //LOG_I("OTA indic!");
    memset(&params, 0, sizeof(params));
    params.attr = &ts_fota_svc.attrs[3];
    params.data = data;
    params.len  = len;
    params.func = NULL;

    bt_gatt_indicate(cn_hdl, &params);

    transaction_id++;
}
struct bt_gatt_notify_params params;
int ts_fota_svc_notify_send(struct bt_conn * cn_hdl, const uint8_t *data, uint16_t len)
{
    if (!tx_enabled) return -1;

    memset(&params, 0, sizeof(params));

    params.attr = &ts_fota_svc.attrs[3];
    params.data = data;
    params.len = len;
    params.func = NULL;
    return tsBleSlave_Notify_ViaNtfParam((uint32_t)cn_hdl, &params);
}

static void ts_fota_svc_send_start_rsp(struct bt_conn * cn_hdl, uint8_t status)
{
    struct ts_fota_ctrl start_rsp;
    start_rsp.type = TS_FOTA_START_RSP;
    start_rsp.u.start_rsp.status = status;

    ts_fota_svc_indication(cn_hdl, (void *)&start_rsp, sizeof(start_rsp));
   // ts_fota_svc_notify_send(cn_hdl, (void *)&start_rsp, sizeof(start_rsp));
}
static void ts_fota_svc_integrity_check_send(struct bt_conn * cn_hdl,uint8_t status)
{
    struct ts_fota_ctrl integrity_check_rsp;
    integrity_check_rsp.type = TS_FOTA_INTEGRITY_CHECK_RSP;
    integrity_check_rsp.u.integrity_check_rsp.status = status;

    ts_fota_svc_indication(cn_hdl, (void *)&integrity_check_rsp, sizeof(integrity_check_rsp));
}

static ssize_t ts_fota_svc_data_send_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                            uint16_t len, uint16_t offset)
{
    LOG_I("sector ack:");
    LOG_HEX(fota_params.ack, TS_FOTA_ACK_BUF_LENGTH_MAX);
    return bt_gatt_attr_read(conn, attr, buf, len, offset, fota_params.ack, TS_FOTA_ACK_BUF_LENGTH_MAX);
}

static ssize_t ts_fota_svc_ctrl_write_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf,
                        uint16_t len, uint16_t offset, uint8_t flags)
{
    struct ts_fota_ctrl *ctrl = (struct ts_fota_ctrl *)buf;
    uint8_t cfm_status = len;

    switch(ctrl->type)
    {
        case TS_FOTA_SIGNATURE_CMD:
        {
            LOG_I("*** signature command 0x0%x ***",ctrl->type);
            memcpy(&fota_params.signature.data[ctrl->u.signature.idx*16],ctrl->u.signature.data,TS_FOTA_SIGNATURE_CMD_DATA_LENGTH);
            LOG_I("signature[%d~%d byte]:",ctrl->u.signature.idx*16,ctrl->u.signature.idx*16+15);
            LOG_HEX(&fota_params.signature.data[ctrl->u.signature.idx*16], 16);
            ts_fota_svc_state_set(TS_FOTA_IDLE);
            break;
        }
        case TS_FOTA_DIGEST_CMD:
        {
            LOG_I("*** digest command 0x0%x ***",ctrl->type);
            memcpy(&fota_params.digest.data[ctrl->u.digest.idx*16],ctrl->u.digest.data,TS_FOTA_DIGEST_CMD_DATA_LENGTH);
            LOG_I("digest[%d~%d byte]:",ctrl->u.digest.idx*16,ctrl->u.digest.idx*16+15);
            LOG_HEX(&fota_params.digest.data[ctrl->u.digest.idx*16], 16);
            ts_fota_svc_state_set(TS_FOTA_IDLE);
            break;
        }
        case TS_FOTA_START_REQ:
        {
            LOG_I("*** ota start command 0x0%x ***",ctrl->type);
            if(ts_fota_svc_state_get()==TS_FOTA_IDLE)
            {
                ts_fota_svc_state_set(TS_FOTA_BUSY);
                fota_params.con_hdl = conn;
                fota_params.new_image.base = ctrl->u.start_req.new_image_base;
                fota_params.new_image.size = ctrl->u.start_req.new_image_size;
                fota_params.segment_data_max_length = ctrl->u.start_req.segment_data_max_length;
                enum ts_fota_start_cfm_status status;
                if(ts_fw_signature_check( &fota_params.signature))
                {
                    status = TS_FOTA_REQ_ACCEPTED;
                    ts_fota_svc_flash_cleanup();
                }
                else
                {
                    status = TS_FOTA_REQ_REJECTED;
                }
                ts_fota_svc_send_start_rsp(conn, status);
                LOG_I("cstatus:%x",status);
            }
            else
            {
                cfm_status = TS_FOTA_CFM_STATUS_BUSY;
            }
            break;
        }
        case TS_FOTA_NEW_SECTOR_CMD:
        {
            LOG_I("*** new sector command 0x0%x ***",ctrl->type);
            fota_params.current_sector = ctrl->u.new_sector.sector_idx;
            memset(fota_params.ack,0,TS_FOTA_ACK_BUF_LENGTH_MAX);
            break;
        }
        case TS_FOTA_INTEGRITY_CHECK_REQ:
        {
            LOG_I("*** integrity check command 0x0%x ***",ctrl->type);
            fota_params.finish_ind->integrity_checking_result = ts_fota_svc_digest_check();
            uint8_t digest_check_status = fota_params.finish_ind->integrity_checking_result ? 0 : 0x80;
            LOG_I("check result:%x",digest_check_status);
            ts_fota_svc_integrity_check_send(conn, digest_check_status);
            break;
        }
        case TS_FOTA_FINISH_CMD:
        {
            LOG_I("*** finish data command 0x0%x ***",ctrl->type);
            if (ctrl->u.finish.status & TS_FOTA_STATUS_MASK)
            {
                struct ts_fota_cfg_info  ota_cfg_info =
                {
                    .pending_ota = TS_FOTA_CHECK_FLAG,
                    .erase_flag  = (ctrl->u.finish.status & TS_FOTA_SETTINGS_ERASE_MASK) ? 1 : 0,
                    .boot_addr   = ctrl->u.finish.boot_addr,
                    .cpy_info    =
                    {
                        .fw_copy_src_addr = ctrl->u.finish.fw_copy_src_addr,
                        .fw_copy_dst_addr = ctrl->u.finish.fw_copy_dst_addr,
                        .fw_copy_size = ctrl->u.finish.fw_copy_size,
                    }
                };
                LOG_I("boot_addr:%x",ctrl->u.finish.boot_addr);
                LOG_I("src_addr:%x",ctrl->u.finish.fw_copy_src_addr);
                LOG_I("dst_add:%x",ctrl->u.finish.fw_copy_dst_addr);
                LOG_I("copy_size:%x",ota_cfg_info.cpy_info.fw_copy_size);
                TS800X_FLASH_PAGE_ERASE(TS_FOTA_CFG_FLASH_BASE_ADDR);   //OTA CFG INFO CLEAR (PAGE ERASE)
                ts800x_Flash_Write(TS_FOTA_CFG_FLASH_BASE_ADDR, (uint8_t *)&ota_cfg_info, sizeof(struct ts_fota_cfg_info));
                if (ctrl->u.finish.status & TS_FOTA_REBOOT_MASK)
                {
                    REG_WRT(0x40000008, 1);  //reset system
                    __WFI();
                }
            }
            ts_fota_svc_state_set(TS_FOTA_IDLE);
            break;
        }
        default:
            break;
    }

    return len;
}

#define CEILING(dividend,divisor) (((dividend) + ((divisor) - 1))/(divisor))
static ssize_t ts_fota_svc_data_rcv_cb(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf,
                        uint16_t length, uint16_t offset, uint8_t flags)
{
    struct ts_fota_data_att *ptr = (struct ts_fota_data_att *)buf;
    uint16_t len;

    if(ptr->segment_id == CEILING(TS_FOTAS_SECTOR_SIZE, fota_params.segment_data_max_length) - 1)
    {
        len = TS_FOTAS_SECTOR_SIZE % fota_params.segment_data_max_length ? TS_FOTAS_SECTOR_SIZE % fota_params.segment_data_max_length : fota_params.segment_data_max_length;
    }else
    {
        len = fota_params.segment_data_max_length;
    }
    uint8_t *data_ptr = ptr->data;
    uint32_t start_addr = fota_params.new_image.base + fota_params.current_sector * TS_FOTAS_SECTOR_SIZE + ptr->segment_id * fota_params.segment_data_max_length;

    uint32_t end_addr = start_addr + len;
    uint32_t page_aligned_addr = (start_addr + TS_FOTAS_PAGE_SIZE) & ~(TS_FOTAS_PAGE_SIZE - 1);
    uint16_t pro_len;

    if (end_addr > page_aligned_addr)
    {
        pro_len = page_aligned_addr - start_addr;

        ts800x_Flash_Write(start_addr, data_ptr, pro_len);
        start_addr += pro_len;
        data_ptr += pro_len;
        len -= pro_len;
        while (len >= TS_FOTAS_PAGE_SIZE)
        {
            ts800x_Flash_Write(start_addr, data_ptr, TS_FOTAS_PAGE_SIZE);
            start_addr += TS_FOTAS_PAGE_SIZE;
            data_ptr += TS_FOTAS_PAGE_SIZE;
            len -= TS_FOTAS_PAGE_SIZE;
        }
        if (len > 0)
        {
            ts800x_Flash_Write(start_addr, data_ptr, len);
        }
    }
    else
    {
        ts800x_Flash_Write(start_addr, data_ptr, len);
    }

    fota_params.ack[ptr->segment_id/8] |= 1 << ptr->segment_id % 8;
    return length;
}

/*******************************************************************************
 End of File
 ******************************************************************************/
