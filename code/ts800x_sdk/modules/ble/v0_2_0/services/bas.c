#include <stddef.h>
#include <string.h>
#include "base/bt_errno.h"

#include "base/bt_common.h"


#include "host/conn.h"
#include "host/gatt.h"
#include "host/uuid.h"

#if defined(CONFIG_BT_CONN)
static uint8_t battery_level = 100;
static uint8_t notif_enabled;
static uint8_t _Bas_PwrState_enNotify;
/* AF:0b 10(present:no) 10(discharging:no) 11(charging:yes) 11(level:yes) */
/* BB:0b 10() 11() 10() 11() */
static uint8_t _Bas_PwrState = 0xAF; // 1:present 2:discharging 3:not charging(chargeable) 4:good level

typedef struct
{
    uint8_t level       :   2;  // good level               [bit1~0]
    uint8_t charging    :   2;  // not charging(chargeable) [bit3~2]
    uint8_t discharging :   2;  // discharging              [bit5~4]
    uint8_t present     :   2;  // present                  [bit7~6]
} BAS_PWR_STATE_ts;

static void blvl_ccc_cfg_changed(const struct bt_gatt_attr *attr, uint16_t value)
{
    notif_enabled = (value == BT_GATT_CCC_NOTIFY);
}

static ssize_t read_blvl(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                         uint16_t len, uint16_t offset)
{
    uint8_t lvl8 = battery_level;

    return bt_gatt_attr_read(conn, attr, buf, len, offset, &lvl8, sizeof(lvl8));
}

static void bpwr_ccc_cfg_changed(const struct bt_gatt_attr *attr, uint16_t value)
{
    _Bas_PwrState_enNotify = (value == BT_GATT_CCC_NOTIFY);
}

static ssize_t read_bpwr(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf,
                         uint16_t len, uint16_t offset)
{
    uint8_t pwr_state = _Bas_PwrState;

    return bt_gatt_attr_read(conn, attr, buf, len, offset, &pwr_state, sizeof(pwr_state));
}

BT_GATT_SERVICE_DEFINE(bas_svc, BT_GATT_PRIMARY_SERVICE(BT_UUID_BAS),
                       BT_GATT_CHARACTERISTIC(BT_UUID_BAS_BATTERY_LEVEL,
                                              BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                                              BT_GATT_PERM_READ, read_blvl, NULL, &battery_level),
                       BT_GATT_CCC(bas_svc, blvl_ccc_cfg_changed, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),

                       BT_GATT_CHARACTERISTIC(BT_UUID_BAS_BATTERY_POWER_STATE,
                                              BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                                              BT_GATT_PERM_READ, read_bpwr, NULL, &_Bas_PwrState),
                       BT_GATT_CCC(bas_svc, bpwr_ccc_cfg_changed, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE)
                       );

uint8_t bt_bas_get_battery_level(void)
{
    return battery_level;
}

int bt_bas_set_battery_level(uint8_t level)
{
    battery_level = level;

    if (!notif_enabled) return -1;

    return bt_gatt_notify(NULL, &bas_svc.attrs[1], &level, sizeof(level));
}

uint8_t bt_bas_get_battery_power_state(void)
{
    return _Bas_PwrState;
}

int bt_bas_set_battery_power_state(uint8_t pwr_state)
{
    _Bas_PwrState = pwr_state;

    if (!_Bas_PwrState_enNotify) return -1;

    return bt_gatt_notify(NULL, &bas_svc.attrs[4], &pwr_state, sizeof(pwr_state));
}
#endif