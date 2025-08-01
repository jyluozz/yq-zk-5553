/*==============================================================================
*	File Name                 KEY_CTRL.H
*	Functional Description    key driver 

==============================================================================*/
#ifndef __KEY_CTRL_H
#define	__KEY_CTRL_H
/* Includes ------------------------------------------------------------------*/
#include "ts800x_ll_gpio.h"
#include "queue.h"
//------------------------------------------------------------------------------
//	macro define
//------------------------------------------------------------------------------

#define P_KEY1_IN TS_GPIO_PIN21
#define P_KEY2_IN TS_GPIO_PIN20
#define P_KEY3_IN TS_GPIO_PIN2
#define P_KEY4_IN TS_GPIO_PIN4
#define P_KEY5_IN TS_GPIO_PIN5
// #define P_KEY6_IN TS_GPIO_PIN19
// #define P_KEY7_IN TS_GPIO_PIN19
// #define P_KEY8_IN TS_GPIO_PIN20
// #define P_KEY9_IN TS_GPIO_PIN0
// #define P_KEY10_IN TS_GPIO_PIN1

// #define KEY_NONE    ((uint16_t)0x0000)
// #define KEY_PREV    ((uint16_t)0x0001)
// #define KEY_L       ((uint16_t)0x0002)
// #define KEY_NEXT    ((uint16_t)0x0004)
// #define KEY_PP      ((uint16_t)0x0008)
// #define KEY_R       ((uint16_t)0x0010)
// #define KEY_PWR     ((uint16_t)0x0020)
// #define KEY_REC     ((uint16_t)0x0040)
// #define KEY_BACK    ((uint16_t)0x0080)
// #define KEY_SHR     ((uint16_t)0x0100)
// #define KEY_MAG     ((uint16_t)0x0200)
// #define KEY_ALL     (KEY_PREV | KEY_L | KEY_NEXT |KEY_PP | KEY_PP | KEY_R | KEY_PWR | KEY_REC | KEY_BACK | KEY_MAG | KEY_SHR)
#define KEY_NONE    ((uint16_t)0x0000)
#define KEY_PWR     ((uint16_t)0x0001)
#define KEY_REC     ((uint16_t)0x0003)
#define KEY_SWAP    ((uint16_t)0x0004)
#define KEY_PP      ((uint16_t)0x0008)

#define KEY_SHR     ((uint16_t)0x0100)
#define KEY_MAG     ((uint16_t)0x0200)
#define KEY_EV_UP   ((uint16_t)0x0300)
#define KEY_EV_DOWN ((uint16_t)0x0400)
#define KEY_ALL     (KEY_PWR | KEY_REC | KEY_SWAP |KEY_PP | KEY_PP)

#define GPIO_KEY_OD_INIT(PIN) ts800x_LL_Gpio_Init(PIN, TS_GPIO_MODE_OUTPUT_OD, TS_GPIO_DRIVE_STRENTH3)
#define GPIO_KEY_PP_INIT(PIN) ts800x_LL_Gpio_Init(PIN, TS_GPIO_MODE_OUTPUT_PP, TS_GPIO_DRIVE_STRENTH3)
#define GPIO_KEY_OUT_SET(PIN) ts800x_LL_Gpio_Output_Set(PIN)
#define GPIO_KEY_OUT_CLR(PIN) ts800x_LL_Gpio_Output_Clr(PIN)
#define GPIO_KEY_OUT_CTRL(PIN,STS) ts800x_LL_Gpio_Set_Output(PIN,STS)
#define GPIO_KEY_IN_INIT(PIN) ts800x_LL_Gpio_Init(PIN, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH3)
#define GPIO_KEY_IN_READ(PIN) ts800x_LL_Gpio_Read_Input_PinState(PIN)
//------------------------------------------------------------------------------
//	type define
//------------------------------------------------------------------------------
typedef enum
{
    TYPE_NULL = 0,
    UP_SHORT_PRESS,
    UP_LONG_PRESS,
    UP_LONG_PRESS_UP,
    LEFT_SHORT_PRESS,
    LEFT_LONG_PRESS,
    LEFT_LONG_PRESS_UP,
    DOWN_SHORT_PRESS,
    DOWN_LONG_PRESS,
    DOWN_LONG_PRESS_UP,
    PP,
    PP_LOCK,
    RIGHT_SHORT_PRESS,
    RIGHT_LONG_PRESS,
    RIGHT_LONG_PRESS_UP,
    POWER,
    SWAP,
    CAMERA,
    CAMERA_CALLOUT,
    BACK,
    MAG,
    SHR,
    MAG_HOLD,
    SHR_HOLD,
    MAG_HOLD_OVER,
    SHR_HOLD_OVER,
    EVUP_HOLD,
    EVDOWN_HOLD,
    EVUP_HOLD_OVER,
    EVDOWN_HOLD_OVER,
} HID_REPORT_TYPE_e;

/* key event type*/
typedef enum
{
    E_PRESS_DOWN = ((uint8_t)0),	//press event
    E_SHORT_PRESS_UP,				//Short press pop-up event
    E_LONG_PRESS_START,				//Long press event
    E_LONG_PRESS_HOLD,				//long press interval trigger event
	E_LONG_PRESS_UP,				//Long press pop-up event
	E_ERROR_PRESS_UP,				//error event
    E_EVENT_NUM,					//event number
    E_NONE_PRESS,					//No keystroke event is triggered
}KEY_EVENT_e;

typedef struct {
    uint16_t idx;
    uint8_t key_pin;
}KEY_PIN_ts;


/* Key value management */
typedef struct
{
    uint16_t tick;					//key current count
    KEY_EVENT_e event;				//key event
    uint8_t state;					//State machine state
    uint16_t cur_key;				//current key value
    uint16_t last_key;				//last key value
    uint16_t avil_value;			//Scannable key
}KEY_DATA_t;
typedef struct
{
    uint8_t sts;//key press status
    uint16_t event;//key event type
    uint16_t value;
}ST_KEY;
extern ST_KEY key_t;
extern CircularQueue keyQueue;

//------------------------------------------------------------------------------
//	para declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//	function declaration
//------------------------------------------------------------------------------
void taskFUN_KeyGpio_Init(void);
void taskFUN_KeyQueueInit(void);
uint8_t taskFUN_KeyQueueEnter(uint8_t key_hid_type);
uint8_t taskFUN_KeyQueuePush(uint8_t *key_hid_type);
void keyCtrl_Enable(uint16_t value);
void keyCtrl_Disable(uint16_t value);
void keyCtrl_KeyScan(ST_KEY* key_t);
void keyCtrl_TypeProc(ST_KEY key_t);
void keyCtrl_HSScan(void);
#endif
