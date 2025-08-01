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

uint32_t adc_value = 0;
uint32_t adc_value1 = 0;

//void clear_ram(void)
//{
//	uint32_t  i;
//
//	for(i=0;i<2048;i +=4)
//	{
//	 *(volatile int *)(0x20002000+i) = 0;
//	}
//}
void delay_us(uint32_t us)
{
    uint32_t i,k;

    for(i=0;i<us;i++)
    {
			for(k=0;k<100;k++)
      __NOP();
    }
}

void adc_init(void)
{
   ADC_StartCalibration();
	
    TS_LL_ADC_CTRL_INIT_ts ADC_init;

    ADC_init.AdcDriveType = ADC_DIVIDER_QUARTER;  //输入分压器控制
    ADC_init.PGA_EN = DISABLE;
    ADC_init.GPA_Gain = 0;                     /*!< Select ADC PGA gain:0~15 * 3dbm*/
    ADC_init.Vin_Sel = ADC_CH_GPIO2;                //输入管脚GPIO6
    ADC_init.Avg_Value = 15;                    /*!< Select ADC average size:0~15, avg =  Avg_value 2*/
    ADC_init.Sample_Mode = ADC_MODE_SINGLE;                   /*!< Select ADC MODE, please refer to the type TS_LL_ADC_MODE_TYPE_te*/
    ADC_init.Trig_Mode = ADC_TRIG_SOFT;
    ADC_init.PWM_Timer = 0;                    /*!<if Trig_Mode = ADC_TRIG_PWM，compulsory*/
    ADC_init.Clk_Delay = 0;                    /*!< Select ADC a:0~15,unit:clk number*/
    ADC_init.Clk_Div = ADC_CLOCK_DIV32;
    ts800x_LL_Adc_Init(&ADC_init);
    ts800x_LL_Adc_Cmd(ENABLE); // enable
}
uint16_t adc_vbat_up_cnt = 0;
uint32_t sample;
int main(void)
{
    void SystemInit (void);
    SystemInit();

    ts800x_HAL_SysTick_Init(1);

    LOG_I("this is ADC test!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");

    adc_init();
    LOG_I("adc init ok. channel:GPIO2 and GPIO6.");

    while(1)
    {
        
      if (0 == adc_vbat_up_cnt) //定时做一次电压电压校准
      {
        // 获取电源电压用做校准, 电压短时间变化不大，则不用在做ADC时进行测试校准，校准周期可以更长。
        // 电池供电时，防止长时间运行电池电压下降，周期性调用这个函数更新电池电压用做校准，可以提高ADC采样精度
        ts800x_LL_Adc_BatUpdate(); 
        adc_vbat_up_cnt = 0;
      }
      adc_vbat_up_cnt++;
      // delay_us(3);
      ts800x_LL_Adc_Set_Channel(ADC_CH_GPIO2);
      adc_value = 0;
      for(uint8_t i=0;i<128;i++)
      {
        sample = ts800x_LL_Adc_Get_SampleAvgexp(3);
        adc_value += ts800x_LL_Adc_Sample_To_Voltage(sample);
      }
      //adc_value += ts800x_LL_Adc_Get_Voltage_Poll();					
      adc_value >>= 7;
      delay_us(1);
      ts800x_LL_Adc_Set_Channel(ADC_CH_GPIO6);
      adc_value1 = 0;
      for(uint8_t i=0;i<128;i++)
      {
        sample = ts800x_LL_Adc_Get_SampleAvgexp(3);
        adc_value1 += ts800x_LL_Adc_Sample_To_Voltage(sample);
      }
      //adc_value += ts800x_LL_Adc_Get_Voltage_Poll();
      adc_value1 >>= 7;
      LOG_I("GPIO2 voltage:%d mv", adc_value/10);
      LOG_I("GPIO6 voltage:%d mv", adc_value1/10);
    }

}

