#include "ts800x_config.h"
#include "ll.h"

static struct ll_conn_set ll_conn_buf[CONFIG_BT_MAX_CONN_NEW];
extern struct ll_conn_set * ll_conn;
extern uint8_t ble_max_conn_nr;

void ll_conn_set_conn_buf()
{
    ble_max_conn_nr = CONFIG_BT_MAX_CONN_NEW;
    ll_conn = ll_conn_buf;
}
