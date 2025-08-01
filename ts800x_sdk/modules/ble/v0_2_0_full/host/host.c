#include "ts800x.h"

#include "ts800x_vtimer.h"
#include "ts800x_sleep.h"
#include "sys_timeout.h"
#include "hci_core.h"
#include "hci_driver.h"

#ifdef TS_HAS_SCH
#include "ts_rtos.h"
#endif

void bt_att_tx_polling();

SleepModes local_sleep_mode = SLEEPMODE_CPU_HALT;

static const struct bt_hci_driver drv = {
    #ifndef TS_BLE_COMID_PATCH
    .open = hci_driver_open,
    #else
    .open = hci_driver_open_patch,
    #endif
    .send = hci_driver_send,
    .polling = hci_driver_polling_work,
};

static void hci_driver_init(void)
{
    bt_hci_driver_register(&drv);
}

void tsBle_Host_Work_Polling()
{
    bt_polling_work();

    bt_att_tx_polling();

    ts800x_Hw_Chk_And_EnIrq();
}

#ifdef TS_HAS_SCH
static void tsBle_Host_Task(void)
{
    while(1) {
        tsBle_Host_Work_Polling();

        #ifdef TS_EN_WDG
        FEED_WTD(TS_FEED_WDG_TIME);
        #endif
    }
}
#endif

void tsBle_Host_Init(bt_ready_cb_t cb)
{
    NVIC_SetPriority(RTC_IRQn, IRQ_HIGH_PRIORITY);
    NVIC_EnableIRQ(RTC_IRQn);

    hci_driver_init();

    bt_enable(cb);

    #ifdef TS_HAS_SCH
    ts_rtos_Add_Task(tsBle_Host_Task, TS_RTOS_PRO_UP_MID, TS_HOST_TASK_SP_SS, TS_CTRL_ARG_FLAG); //v0 host + v0 ctrl, use TS_CTRL_ARG_FLAG
    #endif
}
