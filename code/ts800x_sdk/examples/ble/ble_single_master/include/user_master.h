/******************************************************************************
 * @file:   user_master.h
 * @author: Techstorm Semi Application Team
 * @brief:  user_master head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef USER_MASTER_H
#define	USER_MASTER_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts_ble.h"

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

/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
void userMaster_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result);
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
void userMaster_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle);
/**
 * @brief
 */
void userMaster_CmdInit(void);
/**
 * @brief
 */
void userMaster_CmdProcess(void);
/**
 * @brief
 */
void userMaster_MTU_UpdateReq(void);
/**
 * @brief
 */
void userMaster_PHY_UpdateReq(void);
#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_MASTER_H */
