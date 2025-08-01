/******************************************************************************
 * @file:   user_slave.h
 * @author: Techstorm Semi Application Team
 * @brief:  user_slave head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef USER_SLAVE_H
#define	USER_SLAVE_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts_ble.h"
#include "user_profile_hidkb.h"
#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
/**
 * @brief
 */
typedef enum{
    NONE = 0,
    START,
    IDLE,
    ING,
}STS_e;
/******************************************************************************
 Provide External Const Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Variable Definition
 ******************************************************************************/
/**
 * @brief
 */
extern uint16_t adv_intervasl_type;
extern uint8_t s_mag_firt_flag;//回连后首次按下变焦按键标志
extern uint8_t uc_changing_intavl_flag;
/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
void userSever_Save_Dev(void);
void userSever_AdvIntervalChange(uint16_t adv_interval);
void userSlave_ChangeConIntvl(uint8_t intvl);
uint16_t userSlave_GetConintvl(void);
uint32_t userSever_GetConHandle(void);
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
void userSlave_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result);
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
void userSlave_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle);

/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */

void userSlave_SendAndroid_HidReportProc_10ms(void);
void userSlave_SendIphone_HidReportProc_10ms(void);
void userSlave_Change_SleepInterval(void);
#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_SLAVE_H */
