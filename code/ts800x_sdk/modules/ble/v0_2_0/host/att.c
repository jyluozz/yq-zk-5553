#include "ts800x_config.h"
#include "att.h"
#include "gatt.h"

/* ATT connection specific data */
struct bt_att
{
    struct bt_conn *conn;
    struct bt_att_req *req;
    /* request queue */
    sys_slist_t reqs;
    /* tx queue */
    sys_slist_t tx_queue;
    #if CONFIG_BT_ATT_PREPARE_COUNT > 0
	sys_slist_t		prep_queue;
    #endif

    uint16_t mtu;
};

#ifdef CONFIG_BT_GATT_CLIENT
static struct gatt_sub subscriptions_buf[CONFIG_BT_MAX_CONN_NEW];
extern struct gatt_sub * subscriptions;
#endif

static struct bt_att att_info_buf[CONFIG_BT_MAX_CONN_NEW];
extern struct bt_att * att_info;
extern uint8_t gatt_ccc_nr;

void bt_att_set_att_info_buf()
{
    gatt_ccc_nr = CONFIG_BT_MAX_CONN_NEW;
    att_info = att_info_buf;
    memset(att_info, 0, sizeof(*att_info) * CONFIG_BT_MAX_CONN);
}

void bt_gatt_set_subscriptions_buf()
{
#ifdef CONFIG_BT_GATT_CLIENT
    subscriptions = subscriptions_buf;
    memset(subscriptions_buf, 0, sizeof(*subscriptions) * CONFIG_BT_MAX_CONN);
#endif
}
