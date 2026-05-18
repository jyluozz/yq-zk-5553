/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include "cfg_def_app.h"
#include "ts800x.h"
#include "log.h"
#include <ts800x_hal_systick.h>
#include "ts800x_ll_adc.h"
#include "adc_ctrl.h"
#include "user_slave.h"
#include "led_ctrl.h"
#include "key_ctrl.h"
uint32_t adc_value = 0;
uint32_t adc_ev_value = 0;
uint32_t adc_ms_value = 0;
static uint32_t ts800x_LL_LionConv(uint32_t rdiv, uint32_t volt);

static uint32_t ts800x_LL_LionConv(uint32_t rdiv, uint32_t volt)
{
    uint64_t Rin = ts800x_LL_AdcGetRin();
    uint32_t Vbattery = (uint64_t)volt * (Rin + rdiv) / Rin;
    return Vbattery;  
}
void adcCtrl_init(void)
{
    ADC_StartCalibration();
    GPIO_KEY_PP_INIT(P_KEY6_OUT);
    GPIO_KEY_OUT_CLR(P_KEY6_OUT);
    TS_LL_ADC_CTRL_INIT_ts ADC_init;

    ADC_init.AdcDriveType = ADC_DIVIDER_QUARTER; // 输入分压器控制
    ADC_init.PGA_EN = DISABLE;
    ADC_init.GPA_Gain = 0;                  /*!< Select ADC PGA gain:0~15 * 3dbm*/
    ADC_init.Vin_Sel = ADC_CH_GPIO7;        // 输入管脚GPIO6
    ADC_init.Avg_Value = 7;                 /*!< Select ADC average size:0~15, avg =  Avg_value 2*/
    ADC_init.Sample_Mode = ADC_MODE_SINGLE; /*!< Select ADC MODE, please refer to the type TS_LL_ADC_MODE_TYPE_te*/
    ADC_init.Trig_Mode = ADC_TRIG_SOFT;
    ADC_init.PWM_Timer = 0;            /*!<if Trig_Mode = ADC_TRIG_PWM，compulsory*/
    ADC_init.Clk_Delay = 0;            /*!< Select ADC a:0~15,unit:clk number*/
    ADC_init.Clk_Div = ADC_CLOCK_DIV8; // 推荐使用，在和ble一起工作时，不建议修改
    ts800x_LL_Adc_Init(&ADC_init);
    ts800x_LL_Adc_Cmd(ENABLE); // enable
    uint32_t sta = system_Enter_Critical();
    if (ts800x_LL_Adc_Set_Busy(1))
    {
        ts800x_LL_Adc_BatUpdate();
        adc_value = ts800x_LL_Adc_Get_Voltage_Poll();
        ts800x_LL_Adc_Set_Busy(0);
        adc_value = ts800x_LL_LionConv(67000, adc_value / 10);
    }
    system_Exit_Critical(sta);
}


uint32_t sample;
void adcCtrl_GetVoltage(void)
{
    adc_value = 0;
    static uint16_t adc_voltage_sts_cnt = 0;
    uint32_t sta = system_Enter_Critical();
    if (ts800x_LL_Adc_Set_Busy(1))
    {
        // 获取电源电压用做校准, 电压短时间变化不大，则不用在做ADC时进行测试校准，校准周期可以更长。
        // 电池供电时，防止长时间运行电池电压下降，周期性调用这个函数更新电池电压用做校准，可以提高ADC采样精度
        ts800x_LL_Adc_BatUpdate();
        ts800x_LL_Adc_Set_Channel(ADC_CH_GPIO7);
        adc_value = ts800x_LL_Adc_Get_Voltage_Poll();
        ts800x_LL_Adc_Set_Busy(0);
        adc_value = ts800x_LL_LionConv(67000, adc_value);
        if (3300 > (adc_value / 10))
        {
            adc_voltage_sts_cnt++;
            if (500 < adc_voltage_sts_cnt)
            {
                adc_voltage_sts_cnt = 0;
                if (userSever_GetConHandle() != 0)
                {
                    tsBle_TerminateConnection(userSever_GetConHandle(), 0x13);
                }
                else
                {
                    tsBleSlave_Set_AdvEnable(false);
                }
                GPIO_LED_SET(P_LED_KEY_OUT);
                taskFUN_ChangeLedType(LED_LOW_POWWER_STS); // 低电量提醒
            }
        }
        else
        {
            adc_voltage_sts_cnt = 0;
        }
        LOG_I("gpadc_value:%d mV", adc_value/10);
    }
    system_Exit_Critical(sta);
}
uint16_t  adcCtrl_GetRS(void)
{
    adc_ev_value = 0;
    adc_ms_value = 0;
    uint16_t mag_shr_sts = 0;
    uint16_t ev_change_sts = 0;
    static uint16_t adc_voltage_sts_cnt = 0;
    static uint32_t output_sts = 0;
    GPIO_KEY_OUT_SET(P_KEY6_OUT);
    uint32_t sta = system_Enter_Critical();
    if (ts800x_LL_Adc_Set_Busy(1))
    {
        // 获取电源电压用做校准, 电压短时间变化不大，则不用在做ADC时进行测试校准，校准周期可以更长。
        // 电池供电时，防止长时间运行电池电压下降，周期性调用这个函数更新电池电压用做校准，可以提高ADC采样精度
        ts800x_LL_Adc_BatUpdate();
        ts800x_LL_Adc_Set_Channel(ADC_CH_GPIO15);
        adc_ev_value = ts800x_LL_Adc_Get_Voltage_Poll();
        adc_ev_value = adc_ev_value / 10;

        ts800x_LL_Adc_Set_Channel(ADC_CH_GPIO19);
        adc_ms_value = ts800x_LL_Adc_Get_Voltage_Poll();
        adc_ms_value = adc_ms_value / 10;
        ts800x_LL_Adc_Set_Busy(0);
        system_Exit_Critical(sta);
    }
    else
    {
        system_Exit_Critical(sta);
        GPIO_KEY_OUT_CLR(P_KEY6_OUT);
        return 0xff;
    }
    GPIO_KEY_OUT_CLR(P_KEY6_OUT);
    LOG_I("gpad15_value:%d mV", adc_ev_value);
    if (1400 < adc_ev_value)
        ev_change_sts = KEY_EV_DOWN;
    else if (100 > adc_ev_value)
        ev_change_sts = KEY_EV_UP;
    else
        ev_change_sts = 0;
    if (1400 < adc_ms_value)
        mag_shr_sts = KEY_SHR;
    else if (100 > adc_ms_value)
        mag_shr_sts = KEY_MAG;
    else
        mag_shr_sts = 0;
    LOG_I("gpad19_value:%d mV", adc_ms_value);
    if (KEY_SHR == mag_shr_sts && 0 == ev_change_sts)
        output_sts = KEY_SHR;
    else if (KEY_MAG == mag_shr_sts && 0 == ev_change_sts)
        output_sts = KEY_MAG;
    else if (0 == mag_shr_sts && KEY_EV_UP == ev_change_sts)
        output_sts = KEY_EV_UP;
    else if (0 == mag_shr_sts && KEY_EV_DOWN == ev_change_sts)
        output_sts = KEY_EV_DOWN;
    else
        output_sts = 0;
    return output_sts;
}
