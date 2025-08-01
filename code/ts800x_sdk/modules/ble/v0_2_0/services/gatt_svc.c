#include <stddef.h>
#include <string.h>
#include "base/bt_errno.h"

#include "base/bt_common.h"


#include "host/conn.h"
#include "host/gatt.h"
#include "host/uuid.h"

#define LOG_MODULE_NAME gatt_svc
#include "bt_log.h"

#if defined(CONFIG_BT_CONN)
BT_GATT_SERVICE_DEFINE(_1_gatt_svc, BT_GATT_PRIMARY_SERVICE(BT_UUID_GATT),
#if defined(CONFIG_BT_GATT_SERVICE_CHANGED)
                       /* Bluetooth 5.0, Vol3 Part G:
                        * The Service Changed characteristic Attribute Handle on the server
                        * shall not change if the server has a trusted relationship with any
                        * client.
                        */
                       BT_GATT_CHARACTERISTIC(BT_UUID_GATT_SC, BT_GATT_CHRC_INDICATE,
                                              BT_GATT_PERM_NONE, NULL, NULL, NULL),
                       //BT_GATT_CCC_MANAGED(&sc_ccc, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),
#if defined(CONFIG_BT_GATT_CACHING)
                       BT_GATT_CHARACTERISTIC(BT_UUID_GATT_CLIENT_FEATURES,
                                              BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE,
                                              BT_GATT_PERM_READ | BT_GATT_PERM_WRITE, cf_read,
                                              cf_write, NULL),
                       BT_GATT_CHARACTERISTIC(BT_UUID_GATT_DB_HASH, BT_GATT_CHRC_READ,
                                              BT_GATT_PERM_READ, db_hash_read, NULL, NULL),
#if defined(CONFIG_BT_EATT)
                       BT_GATT_CHARACTERISTIC(BT_UUID_GATT_SERVER_FEATURES, BT_GATT_CHRC_READ,
                                              BT_GATT_PERM_READ, sf_read, NULL, NULL),
#endif /* CONFIG_BT_EATT */
#endif /* CONFIG_BT_GATT_CACHING */
#endif /* CONFIG_BT_GATT_SERVICE_CHANGED */
);
#endif /* defined(CONFIG_BT_CONN) */
