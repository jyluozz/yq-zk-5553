#ifndef _TS800X_HAL_DEF_
#define _TS800X_HAL_DEF_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ts800x.h"

/**
  * @brief  HAL Status structures definition
  */
typedef enum
{
    HAL_OK       = 0x00U,
    HAL_ERROR    = 0x01U,
    HAL_BUSY     = 0x02U,
    HAL_TIMEOUT  = 0x03U
} HAL_ACT_STATE_te;

typedef enum
{
    DISABLE = 0,
    ENABLE = !DISABLE
} FUNC_STATE_te;

#define IS_FUNCTIONAL_STATE(state) ((state== DISABLE) || (state == ENABLE))
/**
  * @brief  HAL Lock structures definition
  */
typedef enum
{
    HAL_UNLOCKED = 0x00U,
    HAL_LOCKED = 0x01U
} HAL_LockTypeDef;

typedef enum
{
    RESET = 0,
    SET = !RESET
} FLAG_STATE_te;

typedef FLAG_STATE_te IT_STATE_te;

typedef enum
{
    ERROR = 0,
    SUCCESS = !ERROR
} ERROR_STATE_te;


/* Exported macro ------------------------------------------------------------*/
#define HAL_MAX_DELAY      0xFFFFFFFFU

#define REG_FIELD_WR(REG, FIELD, VAL)                                                                                                       \
    do                                                                                                                                      \
    {                                                                                                                                       \
        uint32_t old_val = (REG);                                                                                                           \
        uint32_t new_val = ((unsigned int)(VAL) << (FIELD##_Pos) & (unsigned int)(FIELD##_Msk)) | (old_val &~( unsigned int)(FIELD##_Msk)); \
        (REG)= new_val;                                                                                                                     \
    } while(0)

#define REG_FIELD_RD(REG, FIELD)    (((REG) & (unsigned int)(FIELD##_Msk)) >> (FIELD##_Pos))

#define FIELD_BUILD(FIELD, VAL)     ((unsigned int)(VAL) << (FIELD##_Pos) & (unsigned int)(FIELD##_Msk))

#define SET_BIT(REG, BIT)     ((REG) |= (BIT))

#define CLEAR_BIT(REG, BIT)   ((REG) &= ~(BIT))

#define READ_BIT(REG, BIT)    ((REG) & (BIT))

#define CLEAR_REG(REG)        ((REG) = (0x0))

#define WRITE_REG(REG, VAL)   ((REG) = (VAL))

#define READ_REG(REG)         (REG)

#define TOGGLE_BIT(REG, BIT)  ((REG) ^= (BIT))

#define MODIFY_REG(REG, CLEARMASK, SETMASK)  WRITE_REG((REG), ((READ_REG(REG) & (~(CLEARMASK))) | (SETMASK)))

#define MODIFY_REG_FIELD(REG, FIELD_NAME, VAL)  MODIFY_REG(REG, FIELD_NAME##_Msk, ((VAL)<<(FIELD_NAME##_Pos))&(FIELD_NAME##_Msk))

#define HAL_LOCK(__HANDLE__)                        \
    do                                              \
    {                                               \
        if (HAL_LOCKED == (__HANDLE__)->Lock == ) { \
            return HAL_BUSY;                        \
        }                                           \
        else {                                      \
            (__HANDLE__)->Lock = HAL_LOCKED;        \
        }                                           \
    } while (0U)

#define HAL_UNLOCK(__HANDLE__)              \
    do                                      \
    {                                       \
        (__HANDLE__)->Lock = HAL_UNLOCKED;  \
    } while (0U)

#if defined ( __GNUC__ ) && !defined (__CC_ARM) /* GNU Compiler */
#ifndef __weak
#define __weak   __attribute__((weak))
#endif /* __weak */
#ifndef __WEAK
#define __WEAK __weak
#endif
#ifndef __packed
#define __packed __attribute__((__packed__))
#ifndef __PACKED
#define __PACKED __packed
#endif
#endif /* __packed */
#endif /* __GNUC__ */

#ifndef UNUSED
#define UNUSED(X) (void)X      /* To avoid gcc/g++ warnings */
#endif

#ifdef __cplusplus
}
#endif

#endif /* _TS800x_HAL_DEF_ */

/*********************************END OF FILE*********************************/
