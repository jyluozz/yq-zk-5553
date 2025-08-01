#include "ts800x_config.h"
#include "conn.h"

static struct bt_conn acl_conns_buf[CONFIG_BT_MAX_CONN_NEW];
extern struct bt_conn * acl_conns;

void bt_conn_set_acl_conns_buf()
{
    acl_conns = acl_conns_buf;

    memset(acl_conns, 0, sizeof(*acl_conns) * CONFIG_BT_MAX_CONN);
}
