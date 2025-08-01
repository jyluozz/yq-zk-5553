/******************************************************************************
 * @file:   assert.h
 * @author: Techstorm Semi Application Team
 * @brief:  assert head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef ASSERT_H
#define	ASSERT_H

/******************************************************************************
 Include
 ******************************************************************************/
#include <stdint.h>

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
#define ASSERT_LVL_FAULT_IGNORED    0
#define ASSERT_LVL_FAULT_RESET      1
#define ASSERT_LVL_FAULT_HALT       2

#ifndef APP_CFG_ASSERT_LVL
#define APP_CFG_ASSERT_LVL     ASSERT_LVL_FAULT_HALT
#endif
/**
 * @brief
 */
#ifdef APP_CFG_ASSERT_LVL

void assert_failed(uint8_t* file, uint32_t line);

#define ASSERT_OBJECT(expr) ((expr) ? (void)0U : assert_failed((uint8_t *)__FILE__, __LINE__))
#else
#define ASSERT_OBJECT(expr) ((void)0U)
#endif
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

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* ASSERT_H */
