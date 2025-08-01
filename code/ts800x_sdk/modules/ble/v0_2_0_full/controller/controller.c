#include "ts800x.h"

#include "h4_controller.h"

#ifdef TS_HAS_SCH
#include "ts_rtos.h"

void tsBle_Controller_Task(void);
#endif

#ifndef USE_TS_BLE_STACK_LIB
void bt_base_init(void);
#else
void bt_buf_init_ext(void);
void bt_base_init(void (*bt_buf_init_lib)(void));
#endif

#ifdef TS_BLE_HCI_RAM
int hci_driver_open(void* cb);
#endif

void tsBle_Controller_Base_Init(void)
{
    bt_base_init(
        #ifdef USE_TS_BLE_STACK_LIB
        bt_buf_init_ext
        #endif
    );
}

void tsBle_Controller_Init(void * cb)
{
#if defined(TS_BLE_HCI_RAM) && !defined(TS_BLE_HOST_V0)
	hci_driver_open(cb);
#endif

#ifdef TS_BLE_HCI_H4
    h4_open();

#ifdef TS_HAS_SCH
    ts_rtos_Add_Task(tsBle_Controller_Task, TS_RTOS_PRO_HIGH, TS_CTRL_TASK_SP_SS, TS_CTRL_ARG_FLAG);
#endif
#endif
}

#ifdef TS_BLE_HCI_H4
void tsBle_Controller_H4_Rx_Polling()
{
    h4_polling_rx();

    ts800x_Hw_Chk_And_EnIrq();
}

#ifdef TS_HAS_SCH
void tsBle_Controller_Task(void)
{
    while(1){
        tsBle_Controller_H4_Rx_Polling();

        #ifdef TS_EN_WDG
        FEED_WTD(TS_FEED_WDG_TIME);
        #endif
    }
}
#endif

#endif