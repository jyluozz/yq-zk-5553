/******************************************************************************
 * @file:   user_sample_profile.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_sample_profile source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "key_ctrl.h"
#include "user_slave.h"
#include "log.h"
#include "sleep_ctrl.h"
#include "led_ctrl.h"
#include "adc_ctrl.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#define KEY_SCAN_TICK           10//ms   scan unit time: 5ms

#define KEY_ERROR_VALUE         0xFFFF

#define _KEY_NUMBER       4

#define TEST_PRESS_TIME   	 	((uint16_t)(10))	//10s
#define SHORT_PRESS_TIME   	 	((uint16_t)(50/KEY_SCAN_TICK))	//short press time 50ms
#define LONG_PRESS_START_TIME   ((uint16_t)(1000/KEY_SCAN_TICK))//long press time 1000ms
#define LONG_PRESS_HOLD_TIME    ((uint16_t)(300/KEY_SCAN_TICK))	//long press hold time 300ms
/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
 static uint16_t _KEYCTRL_Scan(void);
/******************************************************************************
 Local Variable Definition
 ******************************************************************************/

const KEY_PIN_ts _Key_GPIO_Pin[_KEY_NUMBER] = {{KEY_PWR,P_KEY1_IN}, {KEY_REC,P_KEY2_IN}, {KEY_SWAP,P_KEY3_IN}, {KEY_PP,P_KEY4_IN}};
static uint8_t s_uc_key_hold_flagh = 0;

/* key struct para */
static KEY_DATA_t s_key_data =
{
	.tick = 0,
	.event = E_NONE_PRESS,
	.state = 0,
	.cur_key = 0,
	.last_key = 0,
	.avil_value = 0
};
ST_KEY key_t  =
{
	.sts = 0,
	.event = E_NONE_PRESS,
	.value = KEY_NONE
};

CircularQueue keyQueue;//声明一个键值类型队列

extern uint8_t uc_poweroff_flag;
extern uint8_t key_hid_update;
extern uint32_t ul_DeepSleep_Cnt;
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/******************************************************************************
 * Function:static void _TASK_FUN_KeyGpio_Init(uint8_t level)
 * PreCondition:gpio initialization
 * Input:  voltage level:high or low
 * Output:
 * Return:
 ******************************************************************************/
void taskFUN_KeyGpio_Init(void)
{
    uint8_t i=0;
    for(i=0;i<_KEY_NUMBER;i++)
    {
        GPIO_KEY_IN_INIT(_Key_GPIO_Pin[i].key_pin);
    }
}
/******************************************************************************
 * Function:void taskFUN_KeyQueueInit(void)
 * PreCondition:Key Queue Init
 * Input:  voltage level:high or low
 * Output:
 * Return:
 ******************************************************************************/
void taskFUN_KeyQueueInit(void)
{
    queue_Init(&keyQueue);
}
/******************************************************************************
 * Function:void taskFUN_KeyQueueInit(void)
 * PreCondition:Key Queue Init
 * Input:  voltage level:high or low
 * Output:
 * Return:
 ******************************************************************************/
uint8_t taskFUN_KeyQueueEnter(uint8_t key_hid_type)
{
    uint8_t ret = 0;
    ret = queue_EnQueue(&keyQueue,key_hid_type);
    return ret;
}

/******************************************************************************
 * Function:void taskFUN_KeyQueueInit(void)
 * PreCondition:Key Queue Init
 * Input:  voltage level:high or low
 * Output:
 * Return:
 ******************************************************************************/
uint8_t taskFUN_KeyQueuePush(uint8_t *key_hid_type)
{
    uint8_t ret = 0;
    ret = queue_DeQueue(&keyQueue,key_hid_type);
    return ret;
}

/******************************************************************************
 * Function:static uint16_t Key_Scan(void)
 * PreCondition:key scan and return key value
 * Input:
 * Output:
 * Return:key value
 ******************************************************************************/
static uint16_t _KEYCTRL_Scan(void)
{
	uint16_t value = 0,i=0;
    if(false == uc_poweron_flag)
    {
        for(i=0;i<_KEY_NUMBER;i++)
        {
            if(GPIO_KEY_IN_READ(_Key_GPIO_Pin[i].key_pin) == 0)
            {
                value |= (1<<i);
            }
        }
    }
    if (GPIO_KEY_IN_READ(P_KEY1_IN) == 0)
    {
        value |= KEY_PWR;
    }
    if(0 != value )
    {
        ul_DeepSleep_Cnt = 0;
    }
    return value;
}
/******************************************************************************
 * Function:void keyCtrl_KeyScan(ST_KEY* key_t)
 * PreCondition:key scan and return key value and event
 * Input:key struct para
 * Output:none
 * Return:none
 ******************************************************************************/
void keyCtrl_KeyScan(ST_KEY* key_t)
{
	static uint16_t s_key_old_value = 0,s_key_debounce = 0;
	uint16_t key_value;
	key_value = _KEYCTRL_Scan();
    
	/* key debounce */
	if(key_value != KEY_ERROR_VALUE)
	{
		if(s_key_data.state > 0 && s_key_data.state < 0xff)
		{
			s_key_data.tick++;
		}
		if(s_key_old_value != key_value)
		{
			s_key_old_value = key_value;
			s_key_debounce = 0;
		}
		if(++s_key_debounce >= SHORT_PRESS_TIME)
		{
			s_key_debounce = 0;
			s_key_data.cur_key = key_value;
		}
    }
    if (0 != userSever_GetConHandle() && 0 == s_uc_key_hold_flagh)
    {
        if (s_key_data.cur_key && (false == uc_poweroff_flag))
        {
            GPIO_LED_SET(P_LED_KEY_OUT);
        }
        else
        {
            GPIO_LED_CLR(P_LED_KEY_OUT);
        }
    }

    /* key state control */
    switch (s_key_data.state)
    {
		case 0:
		{
			if(s_key_data.cur_key > 0)		//Key press
			{
				s_key_data.last_key = s_key_data.cur_key;
				if(((s_key_data.cur_key) & (s_key_data.avil_value)) == s_key_data.cur_key)
				{
                    // GPIO_LED_SET(P_LED_KEY_OUT);
					key_t->sts = true;
					key_t->event = E_PRESS_DOWN;
					key_t->value = s_key_data.cur_key;
					s_key_data.state = 1;
				}
				s_key_data.tick = 0;
			}
			else s_key_data.event = E_NONE_PRESS;
		}break;
        case 1:
        {
            if (s_key_data.cur_key == 0) // Short press to spring up
            {
                if (((s_key_data.last_key) & (s_key_data.avil_value)) == s_key_data.last_key)
                {
                    // GPIO_LED_CLR(P_LED_KEY_OUT);
                    key_t->sts = true;
                    key_t->event = E_SHORT_PRESS_UP;
                    key_t->value = s_key_data.last_key;
                }
                s_key_data.state = 0;
            }
            else if (s_key_data.cur_key != s_key_data.last_key) // Key-value error
            {
                if(KEY_REC == s_key_data.cur_key)
                {
                    s_key_data.last_key = s_key_data.cur_key;
                }
                else if(KEY_PWR == s_key_data.cur_key && KEY_REC == s_key_data.last_key)
                {
                    s_key_data.last_key = KEY_REC;
                }
                else
                {
                    s_key_data.state = 0xff;
                }
            }
            else if (s_key_data.tick >= LONG_PRESS_START_TIME && 3 != s_key_data.cur_key) // Key long press
            {
                if (((s_key_data.cur_key) & (s_key_data.avil_value)) == s_key_data.cur_key)
                {
                    // GPIO_LED_SET(P_LED_KEY_OUT);
                    key_t->sts = true;
                    key_t->event = E_LONG_PRESS_START;
                    key_t->value = s_key_data.cur_key;
                }
                s_key_data.tick = 0;
                s_key_data.state = 2;
            }
        }
        break;
        case 2:
		{
			if(s_key_data.cur_key == s_key_data.last_key)	//Press and hold the same key every 1 second
			{

				if(s_key_data.tick >= LONG_PRESS_HOLD_TIME)
				{
					s_key_data.tick = 0;
					s_key_data.state = 2;
					if(((s_key_data.cur_key) & (s_key_data.avil_value)) == s_key_data.cur_key)
					{
                        // GPIO_LED_SET(P_LED_KEY_OUT);
						key_t->sts = true;
						key_t->event = E_LONG_PRESS_HOLD;
						key_t->value = s_key_data.cur_key;
					}
				}
			}
			else if(s_key_data.cur_key == 0)		//Long press to spring up
			{
                s_key_data.tick = 0;
				s_key_data.state = 0;
				if(((s_key_data.last_key) & (s_key_data.avil_value)) == s_key_data.last_key)
				{
                    // GPIO_LED_CLR(P_LED_KEY_OUT);
					key_t->sts = true;
					key_t->event = E_LONG_PRESS_UP;
					key_t->value = s_key_data.last_key;
				}
			}
			else						//key change  error
			{
				s_key_data.state = 0xff;
			}
		}break;

		case 0xff:
		{
			if(s_key_data.cur_key == 0)		//key error process
			{
				s_key_data.state = 0;
				s_key_data.event = E_ERROR_PRESS_UP;
				if(((s_key_data.last_key) & (s_key_data.avil_value)) == s_key_data.last_key)
				{
                    // GPIO_LED_CLR(P_LED_KEY_OUT);
					key_t->sts = true;
					key_t->event = E_ERROR_PRESS_UP;
					key_t->value = s_key_data.last_key;
				}
			}
		}break;
		default:
            s_key_data.state = 0;
        break;
	}
}

/******************************************************************************
 * Function:void keyCtrl_TypeProc(ST_KEY key_t)
 * PreCondition:key event process
 * Input:key struct para
 * Output:none 
 * Return:none
 ******************************************************************************/
void keyCtrl_TypeProc(ST_KEY key_t)
{
    uint8_t hid_report_type = 0;
    static uint16_t s_reset_cnt = 0;
    static uint16_t s_power_flag = 0;
    switch(key_t.event)
    {
        case E_SHORT_PRESS_UP:
        {
            switch(key_t.value)
            {
                // case KEY_L:
                // {
                //     LOG_I("KEY L short press up");
                //     hid_report_type = LEFT_SHORT_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_R:
                // {
                //     LOG_I("KEY KEY_R short press up");
                //     hid_report_type = RIGHT_SHORT_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_PREV:
                // {
                //     LOG_I("KEY KEY_PREV short press up");
                //     hid_report_type = UP_SHORT_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }break;
                // case KEY_NEXT:
                // {
                //     LOG_I("KEY KEY_NEXT short press up");
                //     hid_report_type = DOWN_SHORT_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                case KEY_PP:
                {
                    LOG_I("KEY KEY_PP short press up");
                    hid_report_type = PP_LOCK;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_MAG:
                {
                    LOG_I("KEY KEY_MAG short press up");
                    hid_report_type = MAG;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_SHR:
                {
                    LOG_I("KEY KEY_SHR short press up");
                    hid_report_type = SHR;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_REC:
                {
                    LOG_I("KEY KEY_REC short press up");
                    hid_report_type = CAMERA;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_SWAP:
                {
                    LOG_I("KEY KEY_SWAP short press up");
                    hid_report_type = SWAP;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_PWR:
                {
                    LOG_I("KEY KEY_PWR short press up");
                    hid_report_type = PP;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                default:
                    break;
            }
        }break;

        case E_LONG_PRESS_START:
        {
            switch(key_t.value)
            {
                // case KEY_L:
                // {
                //     LOG_I("KEY L long press satart");
                //     hid_report_type = LEFT_LONG_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_R:
                // {
                //     LOG_I("KEY KEY_R long press satart");
                //     hid_report_type = RIGHT_LONG_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_PREV:
                // {
                //     LOG_I("KEY KEY_PREV long press satart");
                //     hid_report_type = UP_LONG_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_NEXT:
                // {
                //     LOG_I("KEY KEY_NEXT long press satart");
                //     hid_report_type = DOWN_LONG_PRESS;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                case KEY_MAG:
                {
                    LOG_I("KEY KEY_MAG long press satart");
                    LOG_I("change intavl");
                    // userSlave_ChangeConIntvl(16);
                    hid_report_type = MAG_HOLD;
                    s_uc_key_hold_flagh = 1;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_SHR:
                {
                    LOG_I("change intavl");
                    // userSlave_ChangeConIntvl(16);
                    hid_report_type = SHR_HOLD;
                    s_uc_key_hold_flagh = 1;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_EV_UP:
                {
                    LOG_I("KEY KEY_MAG long press satart");
                    LOG_I("change intavl");
                    // userSlave_ChangeConIntvl(16);
                    hid_report_type = EVUP_HOLD;
                    s_uc_key_hold_flagh = 1;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_EV_DOWN:
                {
                    LOG_I("change intavl");
                    // userSlave_ChangeConIntvl(16);
                    hid_report_type = EVDOWN_HOLD;
                    s_uc_key_hold_flagh = 1;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_PWR:
                {
                    LOG_I("KEY_PWR long down ");
                    s_power_flag = 1;
                }
                break;
                default:
                    break;
            }
        }
        break;

        case E_LONG_PRESS_HOLD:
        {
            switch(key_t.value)
            {
                case KEY_PWR:
                {
                    if (1 == s_power_flag)
                    {
                        s_power_flag = 0;
                        LOG_I("KEY KEY_PWR long press up");
                        if (true == uc_poweroff_flag)
                        {
                            uc_poweroff_flag = false;
                            taskFUN_ChangeLedType(LED_SPEED_WKUP);
                        }
                        else
                        {
                            if (0 != userSever_GetConHandle())
                            {
                                tsBle_TerminateConnection(userSever_GetConHandle(), BT_ERR_REMOTE_USER_TERM_CONN);
                            }
                            taskFUN_ChangeLedType(LED_SPEED_TURNOFF);
                        }
                    }
                    if(13 < ++s_reset_cnt)
                    {
                        REG_WRT(0x40000008, 1); // reset system
                        __WFI();
                    }
                }
                break;
                default:
                    break;
            }
        }
        break;

        case E_LONG_PRESS_UP:
        {
            switch (key_t.value)
            {
                // case KEY_L:
                // {
                //     LOG_I("KEY L long press up");
                //     hid_report_type = LEFT_LONG_PRESS_UP;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_R:
                // {
                //     LOG_I("KEY KEY_R long press up");
                //     hid_report_type = RIGHT_LONG_PRESS_UP;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_PREV:
                // {
                //     LOG_I("KEY KEY_PREV long press up");
                //     hid_report_type = UP_LONG_PRESS_UP;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                // case KEY_NEXT:
                // {
                //     LOG_I("KEY KEY_NEXT long press up");
                //     hid_report_type = DOWN_LONG_PRESS_UP;
                //     key_hid_update = 1;
                //     if(taskFUN_KeyQueueEnter(hid_report_type))
                //     {
                //         uc_sys_con_sleep_flag = false;
                //     }
                // }
                // break;
                case KEY_MAG:
                {
                    LOG_I("KEY KEY_MAG long press up");
                    hid_report_type = MAG_HOLD_OVER;
                    s_uc_key_hold_flagh = 0;
                    key_hid_update = 1;
                    if (taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_SHR:
                {
                    LOG_I("KEY KEY_SHR long press up");
                    hid_report_type = SHR_HOLD_OVER;
                    s_uc_key_hold_flagh = 0;
                    key_hid_update = 1;
                    if (taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_EV_UP:
                {
                    LOG_I("KEY KEY_EV_UP long press up");
                    hid_report_type = EVUP_HOLD_OVER;
                    s_uc_key_hold_flagh = 0;
                    key_hid_update = 1;
                    if (taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_EV_DOWN:
                {
                    LOG_I("KEY KEY_EV_DOWN long press up");
                    hid_report_type = EVDOWN_HOLD_OVER;
                    s_uc_key_hold_flagh = 0;
                    key_hid_update = 1;
                    if (taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                default:
                    break;
            }
        }
        break;
        default:
            break;
    }
}

void keyCtrl_HSScan(void)
{
    static uint32_t sh_key_flag = 0;
    static uint32_t sh_key_value = 0;
    // static uint16_t io_cnt = 0;
    // static uint16_t sh_target_cnt_value = 7;
    static uint16_t sh_key_up_cnt = 0;
    if (userSever_GetConHandle())
    {
        // if (sh_target_cnt_value < ++io_cnt)
        // {
        //     io_cnt = 0;
            uint32_t key_value = adcCtrl_GetRS();
            if (0xff != key_value)
            {
                LOG_I("key_value %d------------------------", key_value);
                if (0 != key_value && 0 == sh_key_flag)
                {
                    GPIO_LED_SET(P_LED_KEY_OUT);
                    LOG_I("hs key press");
                    // sh_target_cnt_value = 7;
                    sh_key_up_cnt = 0;
                    key_t.sts = true;
                    key_t.event = E_LONG_PRESS_START;
                    key_t.value = key_value;
                    sh_key_value = key_value;
                    sh_key_flag = 1;
                }
                else if (0 == key_value && 1 == sh_key_flag)
                {
                    if (2 < ++sh_key_up_cnt)
                    {
                        LOG_I("hs key up");
                        sh_key_up_cnt = 0;
                        // sh_target_cnt_value = 7;
                        key_t.sts = true;
                        key_t.event = E_LONG_PRESS_UP;
                        key_t.value = sh_key_value;
                        sh_key_flag = 0;
                        GPIO_LED_CLR(P_LED_KEY_OUT);
                    }
                }
                else
                {
                    sh_key_up_cnt = 0;
                }
            }
            else
            {
                LOG_I("invile");
                // if (14 < sh_target_cnt_value)
                // {
                //     sh_target_cnt_value++;
                // }
                // else
                // {
                //     sh_target_cnt_value = 7;
                // }
            }
        // }
    }
    // else
    // {
    //     io_cnt = 0;
    // }
}

/******************************************************************************
 * Function:void keyCtrl_Disable(uint16_t value)
 * PreCondition:key disable
 * Input:disaable key value
 * Output:
 * Return:
 ******************************************************************************/
void keyCtrl_Disable(uint16_t value)
{
	s_key_data.avil_value &= ~(value);
}
/******************************************************************************
 * Function:void keyCtrl_Enable(uint16_t value)
 * PreCondition:key enable
 * Input:enable key value
 * Output:
 * Return:
 ******************************************************************************/
void keyCtrl_Enable(uint16_t value)
{
	s_key_data.avil_value |= value;
}

