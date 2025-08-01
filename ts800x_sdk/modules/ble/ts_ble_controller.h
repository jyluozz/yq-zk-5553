#ifndef __TS_BLE_CONTROLLER_H__
#define __TS_BLE_CONTROLLER_H__

#include "ts800x_config.h"

typedef void (* host_hci_ram_rx_cb_type)(uint8_t h_tp, uint8_t * data, uint8_t len);

#ifdef TS_BLE_CNTR_V0
#include "controller.h"
#endif

#ifdef TS_BLE_CNTR_V2
#include "nimble_port.h"
#endif

void tsBle_Controller_Init(void * cb);
void tsBle_Controller_Base_Init(void);
#ifdef TS_BLE_HCI_H4
void tsBle_Controller_H4_Rx_Polling(void);
#endif

#ifdef TS_BLE_HCI_RAM
#ifndef TS_BLE_HOST_V0
#define HCI_NONE 0x00
#define HCI_CMD  0x01
#define HCI_ACL  0x02
#define HCI_SCO  0x03
#define HCI_EVT  0x04
#define HCI_ISO  0x05
#endif
#endif

#endif