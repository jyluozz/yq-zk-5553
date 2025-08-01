#include <stdio.h>
#include "string.h"

#include "ts800x.h"
#include "common/bt_buf.h"
#include "ll.h"
#include "ts_ble_stack_ver.h"

uint8_t __dyn_ram[TS_BT_BUF_SIZE] __aligned(4);

void bt_buf_init(uint8_t* ram_start, uint16_t ram_size)
{
    bt_buf_max_len = BT_BUF_SIZE(251);

    bt_buf_cnt_info[BT_BUF_CMD][0]     = CONFIG_BT_BUF_CMD_TX_COUNT;
    bt_buf_cnt_info[BT_BUF_EVT][0]     = CONFIG_BT_BUF_EVT_RX_COUNT;
    bt_buf_cnt_info[BT_BUF_ACL_OUT][0] = CONFIG_BT_BUF_ACL_TX_COUNT;
    bt_buf_cnt_info[BT_BUF_ACL_IN][0]  = CONFIG_BT_BUF_ACL_RX_COUNT;

    simple_buf_init_buf((uint32_t *)ram_start, ram_size >> 2);
}

void bt_buf_init_ext(void)
{
    ll_ver_nr = BT_HCI_VERSION_5_2;
    ll_company_id = TS_BT_COMPANY_ID;
    ll_subv_nr = TS_BT_SUBVERSION_NUMBER;

    bt_buf_init(__dyn_ram, sizeof(__dyn_ram));
}

const char *ts_ble_stack_build_time()
{
    return TS_BLE_STACK_VER_COMPILE_TIME;
}