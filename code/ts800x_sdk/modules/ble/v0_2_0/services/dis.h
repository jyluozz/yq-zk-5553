#ifndef _SERVICES_DIS_H_
#define _SERVICES_DIS_H_

#include "base/bt_common.h"

#include "host/gatt.h"

#ifdef __cplusplus
extern "C" {
#endif


#ifndef CONFIG_BT_DIS_STR_MAX
#define CONFIG_BT_DIS_STR_MAX 23
#endif

#ifndef CONFIG_BT_DIS_MODEL
#define CONFIG_BT_DIS_MODEL "TS800x Soc"
#endif

#ifndef CONFIG_BT_DIS_MANUF
#define CONFIG_BT_DIS_MANUF "Techstorm Semi"
#endif

#ifndef CONFIG_BT_DIS_MANUF
#define CONFIG_BT_DIS_PNP 1
#endif

#ifndef CONFIG_BT_DIS_MANUF
#define CONFIG_BT_DIS_PNP_VID_SRC 1
#endif

#ifndef CONFIG_BT_DIS_MANUF
#define CONFIG_BT_DIS_PNP_VID 0x0
#endif

#ifndef CONFIG_BT_DIS_MANUF
#define CONFIG_BT_DIS_PNP_PID 0x0
#endif

#ifndef CONFIG_BT_DIS_MANUF
#define CONFIG_BT_DIS_PNP_VER 0x1
#endif

extern const struct bt_gatt_service_static dis_svc;

#ifdef CONFIG_BT_DIS_SERIAL_NUMBER
void bt_dis_set_sn_str(const char * new_sn_str);
const char *bt_dis_get_sn_str();
#endif

#ifdef __cplusplus
}
#endif

#endif /* _SERVICES_DIS_H_ */