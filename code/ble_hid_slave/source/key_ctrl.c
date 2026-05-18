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
extern bool uc_EvSwitvchSts;
extern uint8_t g_ucEvChangeOver;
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
#define LONG_PRESS_HOLD_TIME    ((uint16_t)(1000/KEY_SCAN_TICK))	//long press hold time 1000ms
#define DOUBLE_CLICK_TIME       ((uint16_t)(300/KEY_SCAN_TICK))	//double click time 300ms

#define POWER_DEBOUNCE_TIME  50  // 消抖时间 50 * 10ms = 500ms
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

const KEY_PIN_ts _Key_GPIO_Pin[_KEY_NUMBER] = {{KEY_PP_SHORT,P_KEY1_IN}, {KEY_PWR,P_KEY2_IN}, {KEY_SWAP,P_KEY3_IN}, {KEY_PP,P_KEY4_IN}};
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

/* double click detection */
static uint8_t s_wait_double = 0;
static uint16_t s_first_key = 0;
static uint16_t s_double_tick = 0;
ST_KEY key_t  =
{
	.sts = 0,
	.event = E_NONE_PRESS,
	.value = KEY_NONE
};

CircularQueue keyQueue;//声明一个键值类型队列

uint8_t uc_pp_lock_flag = 0;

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
    GPIO_KEY_IN_FLOAT_INIT(P_KEY5_IN);
}

void taskFUN_KeyPowerGpio_Deinit(void)
{
    GPIO_KEY_OD_INIT(P_KEY5_IN);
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
    if(false == uc_poweron_flag && 0 != userSever_GetConHandle())
    {
        for(i=0;i<_KEY_NUMBER;i++)
        {
            if(GPIO_KEY_IN_READ(_Key_GPIO_Pin[i].key_pin) == 0)
            {
                value |= (1<<i);
            }
        }
    }
    if (GPIO_KEY_IN_READ(P_KEY1_IN) == 0 && GPIO_KEY_IN_READ(P_KEY2_IN) == 0)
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
	/* double click timeout check */
	if (s_wait_double)
	{
		if (++s_double_tick >= DOUBLE_CLICK_TIME)
		{
			/* timeout, trigger short press event */
			if (((s_first_key) & (s_key_data.avil_value)) == s_first_key)
			{
				key_t->sts = true;
				key_t->event = E_SHORT_PRESS_UP;
				key_t->value = s_first_key;
			}
			s_wait_double = 0;
			s_double_tick = 0;
			/* reset state if in wait double click state */
			if (s_key_data.state == 3 || s_key_data.state == 4)
			{
				s_key_data.state = 0;
			}
		}
	}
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
    if (0 != userSever_GetConHandle() && 0 == s_uc_key_hold_flagh &&(LED_SPEED_EV != taskFUN_GetLedType()))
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
					/* check if this is a double click second press */
					if (s_wait_double && s_key_data.cur_key == s_first_key)
					{
						/* second press for double click */
						s_wait_double = 0;  // captured
						s_key_data.state = 4;  // enter second press state
					}
					else
					{
						/* normal press */
						if (s_wait_double)
						{
							/* different key pressed, cancel double click wait */
							s_wait_double = 0;
						}
						s_key_data.state = 1;
					}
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
                    /* enter double click wait state */
                    s_wait_double = 1;
                    s_first_key = s_key_data.last_key;
                    s_double_tick = 0;
                    s_key_data.state = 3;  // wait for double click
                    /* do not trigger short press event now */
                }
                // s_key_data.state = 0; // moved above
            }
            else if (s_key_data.cur_key != s_key_data.last_key) // Key-value error
            {
                if(KEY_PWR == s_key_data.cur_key)
                {
                    s_key_data.last_key = s_key_data.cur_key;
                }
            }
            else if (s_key_data.tick >= LONG_PRESS_START_TIME) // Key long press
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

		case 3:  // wait for double click
		{
			/* double click timeout handled at function start */
			if (s_key_data.cur_key == s_first_key && s_key_data.cur_key != 0)
			{
				/* same key pressed again, enter second press state */
				s_wait_double = 0;  // second press captured
				s_key_data.last_key = s_key_data.cur_key;
				s_key_data.state = 4;  // second press down
				s_key_data.tick = 0;
			}
			else if (s_key_data.cur_key != 0 && s_key_data.cur_key != s_first_key)
			{
				/* different key pressed, cancel double click wait */
				s_wait_double = 0;
				s_key_data.state = 0;
			}
			/* else still waiting */
		}break;

		case 4:  // second press down
		{
			if (s_key_data.cur_key == 0) // second press released
			{
				/* trigger double click event */
				if (((s_key_data.last_key) & (s_key_data.avil_value)) == s_key_data.last_key)
				{
					key_t->sts = true;
					key_t->event = E_DOUBLE_CLICK;
					key_t->value = s_key_data.last_key;
				}
				s_key_data.state = 0;
				s_wait_double = 0;
			}
			else if (s_key_data.cur_key != s_key_data.last_key) // key changed
			{
				s_key_data.state = 0xff;
			}
			else if (s_key_data.tick >= LONG_PRESS_START_TIME) // long press on second press
			{
				/* treat as long press */
				if (((s_key_data.cur_key) & (s_key_data.avil_value)) == s_key_data.cur_key)
				{
					key_t->sts = true;
					key_t->event = E_LONG_PRESS_START;
					key_t->value = s_key_data.cur_key;
				}
				s_key_data.tick = 0;
				s_key_data.state = 2;  // enter long press hold state
				s_wait_double = 0;
			}
			/* else still pressed */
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
                case KEY_PP:
                {
                    hid_report_type = PP_LOCK;
                    key_hid_update = 1;
                    if (0 == uc_pp_lock_flag)
                    {
                        uc_pp_lock_flag = 1;
                    }
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;

                case KEY_PWR:
                {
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
                    hid_report_type = SWITCH_FCUS;
                    key_hid_update = 1;
                    if(taskFUN_KeyQueueEnter(hid_report_type))
                    {
                        uc_sys_con_sleep_flag = false;
                    }
                }
                break;
                case KEY_PP_SHORT:
                {
                    if (uc_pp_lock_flag)
                    {
                        uc_pp_lock_flag = 0;
                    }
                    else
                    {
                        hid_report_type = PP;
                        key_hid_update = 1;
                        if (taskFUN_KeyQueueEnter(hid_report_type))
                        {
                            uc_sys_con_sleep_flag = false;
                        }
                    }
                }
                break;
                default:
                    break;
            }
        }break;

        case E_DOUBLE_CLICK:
        {
            switch(key_t.value)
            {
                case KEY_SWAP:
                {
                    hid_report_type = SWAP;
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
                case KEY_MAG:
                {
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
                    if (uc_pp_lock_flag)
                    {
                        hid_report_type = EVUP_HOLD;
                        s_uc_key_hold_flagh = 1;
                        key_hid_update = 1;
                        if (taskFUN_KeyQueueEnter(hid_report_type))
                        {
                            uc_sys_con_sleep_flag = false;
                        }
                    }
                }
                break;
                case KEY_EV_DOWN:
                {
                    if (uc_pp_lock_flag)
                    {
                        hid_report_type = EVDOWN_HOLD;
                        s_uc_key_hold_flagh = 1;
                        key_hid_update = 1;
                        if (taskFUN_KeyQueueEnter(hid_report_type))
                        {
                            uc_sys_con_sleep_flag = false;
                        }
                    }
                }
                break;
                case KEY_PWR:
                {
                    LOG_I("KEY_PWR long down ");
                    s_power_flag = 1;
                }
                break;
                case KEY_PP:
                {
                    uc_EvSwitvchSts = !uc_EvSwitvchSts;
                    taskFUN_ChangeLedType(LED_SPEED_EV);   //EV切换状态灯
                    GPIO_LED_CLR(P_LED_KEY_OUT);
                    hid_report_type = PP_LOCK;
                    key_hid_update = 1;
                    if (0 == uc_pp_lock_flag)
                    {
                        uc_pp_lock_flag = 1;
                    }
                    if(taskFUN_KeyQueueEnter(hid_report_type))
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

        case E_LONG_PRESS_HOLD:
        {
            switch(key_t.value)
            {
                case KEY_PWR:
                {
                    if(5 < ++s_reset_cnt)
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
                    if (uc_pp_lock_flag)
                    {
                        if ((uc_EvSwitvchSts && (IPHONE == uc_CurConPhoneType)) || ((ANDROID == uc_CurConPhoneType))){
                            hid_report_type = EVUP_HOLD_OVER;
                            s_uc_key_hold_flagh = 0;
                            key_hid_update = 1;
                            if (taskFUN_KeyQueueEnter(hid_report_type)) {
                                uc_sys_con_sleep_flag = false;
                            }
                        }
                        else
                            g_ucEvChangeOver = 1;
                    }
                }
                break;
                case KEY_EV_DOWN:
                {
                    if (uc_pp_lock_flag)
                    {
                        if((uc_EvSwitvchSts && (IPHONE == uc_CurConPhoneType))||((ANDROID == uc_CurConPhoneType))){
                            hid_report_type = EVDOWN_HOLD_OVER;
                            s_uc_key_hold_flagh = 0;
                            key_hid_update = 1;
                            if (taskFUN_KeyQueueEnter(hid_report_type))
                            {
                                uc_sys_con_sleep_flag = false;
                            }
                        }
                        else
                            g_ucEvChangeOver = 1;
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
    static uint16_t sh_key_up_cnt = 0;
    uint32_t key_value = adcCtrl_GetRS();
    if (0xff != key_value)
    {
        LOG_I("key_value %d------------------------", key_value);
        if (0 != key_value && 0 == sh_key_flag)
        {
            if (3 < ++sh_key_up_cnt)
            {
                sh_key_up_cnt = 0;
                key_t.sts = true;
                key_t.event = E_LONG_PRESS_START;
                key_t.value = key_value;
                sh_key_value = key_value;
                sh_key_flag = 1;
                GPIO_LED_SET(P_LED_KEY_OUT);
            }
        }
        else if ((0 == key_value || sh_key_value != key_value) && 1 == sh_key_flag)
        {
            if (3 < ++sh_key_up_cnt)
            {
                sh_key_up_cnt = 0;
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
    }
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

void keyCtrl_PowerCtrl(void)
{
    static uint8_t s_ucPowerCnt = 0;
    static uint8_t s_ucLastLevel = 0xFF;

    /* 拨码开关(P_KEY5_IN)电平定义(默认上拉):
     * - 高电平：关机(Power OFF)
     * - 低电平：开机(Power ON)
     *
     * 通过消抖后触发开/关机流程，并用 g_ucPowerSts 指示当前/目标开关机状态。
     */
    const uint8_t cur_level = (GPIO_KEY_IN_READ(P_KEY5_IN) ? 1u : 0u); /* 1=高电平, 0=低电平 */

    /* 电平发生变化则重新消抖 */
    if (cur_level != s_ucLastLevel)
    {
        s_ucLastLevel = cur_level;
        s_ucPowerCnt = 0;
    }

    /* 电平稳定未达到时间，不触发任何动作 */
    if (s_ucPowerCnt < POWER_DEBOUNCE_TIME)
    {
        s_ucPowerCnt++;
        return;
    }

    /* 消抖完成：根据稳定电平触发开/关机 */
    if (0 == cur_level){
        /* 低电平 - 关机 */
        if (false == uc_poweroff_flag && g_ucPowerSts != 2)
        {
            g_ucPowerSts = 2; /* 目标关机 */
            /* 可选：尽快结束连接，减少关机等待时间 */
            if (0 != userSever_GetConHandle()){
                tsBle_TerminateConnection(userSever_GetConHandle(), BT_ERR_REMOTE_USER_TERM_CONN);
            }
            taskFUN_ChangeLedType(LED_SPEED_TURNOFF);
        }
    }
    else
    {
        /* 高电平 - 开机 */
        if (true == uc_poweroff_flag && g_ucPowerSts != 1){
            g_ucPowerSts = 1; /* 目标开机 */
            taskFUN_ChangeLedType(LED_SPEED_WKUP);
        }
    }
}
