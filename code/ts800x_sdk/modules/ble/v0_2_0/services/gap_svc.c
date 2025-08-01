#include <stddef.h>
#include <string.h>
#include "base/bt_errno.h"

#include "base/bt_common.h"

#include "utils/byteorder.h"


#include "host/conn.h"
#include "host/gatt.h"
#include "host/uuid.h"
#include "host/hci_core.h"

#define LOG_MODULE_NAME gap_svc
#include "bt_log.h"

#if defined(CONFIG_BT_CONN)
static ssize_t read_name(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                         uint16_t len, uint16_t offset)
{
    const char *name = CONFIG_BT_DEVICE_NAME;

    return bt_gatt_attr_read(conn, attr, buf, len, offset, name, strlen(name));
}

static ssize_t read_appearance(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                               uint16_t len, uint16_t offset)
{
    uint16_t appearance = sys_cpu_to_le16(CONFIG_BT_DEVICE_APPEARANCE);

    return bt_gatt_attr_read(conn, attr, buf, len, offset, &appearance, sizeof(appearance));
}

#ifdef CONFIG_BT_GAP_PERIPHERAL_PREF_PARAMS
static ssize_t read_ppcp(struct bt_conn *conn, const struct bt_gatt_attr *attr,
            void *buf, uint16_t len, uint16_t offset)
{
    struct __packed {
        uint16_t min_int;
        uint16_t max_int;
        uint16_t latency;
        uint16_t timeout;
    } ppcp;

    ppcp.min_int = sys_cpu_to_le16(CONFIG_BT_PERIPHERAL_PREF_MIN_INT);
    ppcp.max_int = sys_cpu_to_le16(CONFIG_BT_PERIPHERAL_PREF_MAX_INT);
    ppcp.latency = sys_cpu_to_le16(CONFIG_BT_PERIPHERAL_PREF_LATENCY);
    ppcp.timeout = sys_cpu_to_le16(CONFIG_BT_PERIPHERAL_PREF_TIMEOUT);

    return bt_gatt_attr_read(conn, attr, buf, len, offset, &ppcp,
                sizeof(ppcp));
}
#endif

#define GAP_APPEARANCE_PROPS         BT_GATT_CHRC_READ
#define GAP_APPEARANCE_PERMS         BT_GATT_PERM_READ
#define GAP_APPEARANCE_WRITE_HANDLER NULL

BT_GATT_SERVICE_DEFINE(_2_gap_svc, BT_GATT_PRIMARY_SERVICE(BT_UUID_GAP),

                       BT_GATT_CHARACTERISTIC(BT_UUID_GAP_DEVICE_NAME, BT_GATT_CHRC_READ,
                                              BT_GATT_PERM_READ, read_name, NULL, NULL),
                       BT_GATT_CHARACTERISTIC(BT_UUID_GAP_APPEARANCE, GAP_APPEARANCE_PROPS,
                                              GAP_APPEARANCE_PERMS, read_appearance,
                                              GAP_APPEARANCE_WRITE_HANDLER, NULL),
                       #ifdef CONFIG_BT_GAP_PERIPHERAL_PREF_PARAMS
                       BT_GATT_CHARACTERISTIC(BT_UUID_GAP_PPCP, BT_GATT_CHRC_READ,
                                              BT_GATT_PERM_READ, read_ppcp,
                                              NULL, NULL),
                       #endif

);

#endif /* defined(CONFIG_BT_CONN) */