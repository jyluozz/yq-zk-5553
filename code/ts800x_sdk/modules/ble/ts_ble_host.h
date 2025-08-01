#ifndef __TS_BLE_HOST_H__
#define __TS_BLE_HOST_H__

#include "ts800x_config.h"

#ifdef TS_BLE_HOST_V0
#include "host.h"
#endif

#ifdef TS_BLE_HOST_V1
#include "port.h"
#endif

#ifdef TS_BLE_HOST_V2
#include "nimble_port.h"
#endif

#include "hci_core.h"

void tsBle_Host_Init(bt_ready_cb_t cb);

#ifndef TS_HAS_SCH
void tsBle_Host_Work_Polling(void);
#endif

#endif