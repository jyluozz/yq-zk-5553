/******************************************************************************
 * @file:   main.c
 * @author: Techstorm Semi Application Team
 * @brief:  main source file
 *
 * @date:   Created on 2025-04-21
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_app.h"
#include "ts800x.h"
#include "log.h"
#include "ts800x_single_2g4.h"
#include "ts800x_sleep_2g4.h"

#include "ts800x_ll_adc.h"

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
void SystemInit(void);
/******************************************************************************
 Local Macro Definition
 ******************************************************************************/


/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview: Initialize the required apps, and manage the apps process
 * Note:
 ******************************************************************************/
#define SLEEP_ELAPSE 1000   //ms
#define TS_EN_DEEP_SLEEP_APP


#ifdef TS_EN_DEEP_SLEEP_APP
//#define TS_2G4_TX_RX_RUN_ON_RAM			//if need more low power
#endif

void ts800x_Set_High_Perf(uint8_t en);
void RF_2G4_PrepareStart(void);
void RF_2G4_UpdateDesc_TxPkt(void);
void RF_2G4_UpdateDesc_RxPkt(void);
void delay_us(uint32_t);
void delay_ms(uint32_t);

extern RF_2G4_PARAM_ts rf_2g4_mgr;

uint8_t tx_ble_adv_data_buf[] = {
    //BLE ADV HDR
    0x42, 0x10,   //ADV TYPE, RFU, TX/RX ADDR, LEN = 6(DEVICE ADDR) + PAYLOAD LEN
    0x01, 0x00, 0x00, 0x00, 0x00, 0xC1,  //DEVICE ADDR

    //PAYLOAD
    0x02, 0x01, 0x06, 0x06, 0x09, 0x54, 0x53, 0x2D, 0x4C, 0x50,
};

//only for demo
#define RX_DATA_LEN  (sizeof(tx_ble_adv_data_buf))
#define MAX_RX_DATA_BUF_LEN  256
uint32_t rx_ble_adv_data_buf[MAX_RX_DATA_BUF_LEN];

int  sync_cnts, crc_ok_cnts;
//if need to call when not wakeup fully, MUST put ts2G4_Sync_End_It into RAM, and DO NOT CALL functions at FLASH SECTION
//otherwise, can put into FLASH(delete __RAM_CODE_SECTION)
//when sync ok, this callback will be called
//OP: will call one time per-rxok
__RAM_CODE_SECTION
void ts2G4_Sync_End_It()
{
    sync_cnts++;
}


//if need to call when not wakeup fully, MUST put ts2G4_Rx_End_It into RAM, and DO NOT CALL functions at FLASH SECTION
//otherwise, can put into FLASH(delete __RAM_CODE_SECTION)
__RAM_CODE_SECTION
void ts2G4_Rx_End_It(uint8_t is_crc_err)
{//if call ts2G4_Rx_End_It when not wakeup fully, should not call LOG(@flash)
    //TODO: your code start
	
    if (!is_crc_err)
    {//data is rcved into rx_ble_adv_data_buf
        crc_ok_cnts++;
				#ifndef TS_2G4_TX_RX_RUN_ON_RAM
        LOG_I("crc ok, first byte: %02x, len = %d\n", rf_2g4_mgr.autoLen_headerSign, rf_2g4_mgr.fifoLen);
				#endif
    }

}

__RAM_CODE_SECTION
void ts2G4_Tx_End_It(void)
{ //if call ts2G4_Rx_End_It when not wakeup fully, should not call LOG(@flash)
		;
}

//wkup_type: 0 timeout,  != 0 GPIO trigger, mask
//return: 0 goto sleep again, 1 fully wake-up
//Note: DO NOT CALL ts2G4_sleep_goto_sleep in sleep_wkup_worker
__RAM_CODE_SECTION
uint8_t ts2G4_Sleep_Wakeup_worker(uint32_t wkup_type)
{
    #ifdef TS_EN_WDG
    FEED_WTD(TS_FEED_WDG_TIME);
    #endif

    if (wkup_type)  return 1;  //wakeup fully

	  //TODO: If you want to achieve lower power consumption, you can do some application processing here. This function returns 0,no	need to enter the main loop. 

		__enable_irq();
		int chl_idx = 0;
    uint8_t chl_map[3];
    uint8_t ble_chl_map[3];
	
    chl_map[0] = 38;
    chl_map[1] = 62;
    chl_map[2] = 116;
    ble_chl_map[0] = 37;
    ble_chl_map[1] = 38;
    ble_chl_map[2] = 39;

    while(1)
    {
				#ifdef TS_2G4_EN_AUTO_LEN
				rf_2g4_mgr.autoLen_headerSign = 0x42;
				ts2G4_Single_TxData((uint8_t*)tx_ble_adv_data_buf + 2, sizeof(tx_ble_adv_data_buf) - 2 ,chl_map[chl_idx], ble_chl_map[chl_idx]);
				#else
				ts2G4_Single_TxData((uint8_t*)tx_ble_adv_data_buf, sizeof(tx_ble_adv_data_buf) , chl_map[chl_idx], ble_chl_map[chl_idx]);
				#endif //TS_2G4_EN_AUTO_LEN
						
				while(rf_2g4_mgr.status_WTR == 1) 
				{
						__WFI();
				}
				chl_idx++;
        if (chl_idx >= sizeof(chl_map))
        {
            break;
        }
			}
		__disable_irq();
		#ifdef TS_2G4_TX_RX_RUN_ON_RAM	
		return 0; //0:not wakeup fully;1:wakeup fully	
		#else
		return 1; //0:not wakeup fully;1:wakeup fully
    #endif		
}

void adc_init(void)
{
  ADC_StartCalibration();

   TS_LL_ADC_CTRL_INIT_ts ADC_init;

   ADC_init.AdcDriveType = ADC_DIVIDER_PASS;  //输入分压器控制
   ADC_init.PGA_EN = DISABLE;
   ADC_init.GPA_Gain = 0;                     /*!< Select ADC PGA gain:0~15 * 3dbm*/
   ADC_init.Vin_Sel = ADC_CH_GPIO2;                //输入管脚GPIO2
   ADC_init.Avg_Value = 7;                    /*!< Select ADC average size:0~15, avg =  Avg_value 2*/
   ADC_init.Sample_Mode = ADC_MODE_SINGLE;    /*!< Select ADC MODE, please refer to the type TS_LL_ADC_MODE_TYPE_te*/
   ADC_init.Trig_Mode = ADC_TRIG_SOFT;
   ADC_init.PWM_Timer = 0;                    /*!<if Trig_Mode = ADC_TRIG_PWM，compulsory*/
   ADC_init.Clk_Delay = 0;                    /*!< Select ADC a:0~15,unit:clk number*/
   ADC_init.Clk_Div = ADC_CLOCK_DIV8;         //推荐使用，在和ble一起工作时，不建议修改
   ts800x_LL_Adc_Init(&ADC_init);
   ts800x_LL_Adc_Cmd(ENABLE); // enable
}
//ADC采样需要避免和RF同时工作，否则影响ADC采样结果
static void app_get_voltage()
{
    uint32_t sample;
    static uint16_t adc_vbat_up_cnt = 0;

	  ts800x_LL_Adc_Set_Busy(1);
    if (30 == adc_vbat_up_cnt) //定时做一次电压电压校准
    {
      // 获取电源电压用做校准, 电压短时间变化不大，则不用在做ADC时进行测试校准，校准周期可以更长。
      // 电池供电时，防止长时间运行电池电压下降，周期性调用这个函数更新电池电压用做校准，可以提高ADC采样精度
      ts800x_LL_Adc_BatUpdate(); 
      adc_vbat_up_cnt = 0;
    }
    ts800x_LL_Adc_Set_Channel(ADC_CH_GPIO2);

    sample = ts800x_LL_Adc_Get_SampleAvgexp(3);
    sample = ts800x_LL_Adc_Sample_To_Voltage(sample);
    ts800x_LL_Adc_Set_Busy(0);
    LOG_I("GPIO2 voltage:%d mv", sample/10);
}
int main(void)
{

    SystemInit();
		delay_ms(2000);
	 // ts800x_Set_High_Perf(1);
    ts800x_Rf_Init();

    RF_2G4_PARAM_ts tmp_rf_cfg = {
        .channel = 64,
        .phyMode = RF_2G4_RATE_1M,  //2M: RF_2G4_RATE_125k
        .preambleLen = 1, //2M: 2

        .accessCode = { 0xD6, 0xBE, 0x89, 0x8E },
        .accessLen = 4,

        .whiteEn = 0,
        .whiteInit = 37,

        .crcEn = 1,
        .crcLen = 3,
        .crcInit = 0x555555,
        .crcPoly = 0x100065b,

        .rxTimeout = 30 * 1000, // unit by us, max 64*1000 us
        .fifoLen   = RX_DATA_LEN, //max

#ifdef TS_2G4_EN_AUTO_LEN
        .autoLen_size = 8,
        .autoLen_preSize = 8,
        .autoLen_headerSign = 0x42,
#endif
    };

    ts2G4_Single_Init(&tmp_rf_cfg);

		ts800x_Rf_Set_TxPower(0); 
		
    RF_2G4_PrepareStart();
    RF_2G4_UpdateDesc_TxPkt();
    RF_2G4_UpdateDesc_RxPkt();

	  //OTP
	  REG_WRT(0x40000050, 0);
		
		//set whiten option
    ts2G4_Single_EnWhiten_Tx(1);
    ts2G4_Single_EnWhiten_Rx(1);
		
    //set sleep len and goto sleep
    ts2G4_Single_SleepTime(SLEEP_ELAPSE);

		LOG_I("2G4 init ok!\n");
	
    while(1)
    {
        #ifdef TS_EN_WDG
        FEED_WTD(TS_FEED_WDG_TIME);
        #endif

        #ifdef TS_EN_DEEP_SLEEP_APP
        //TODO: do your bussiness
        ts2G4_sleep_goto_sleep();
			  LOG_I("wakeup fully!");
				#ifdef TS_2G4_TX_RX_RUN_ON_RAM
			  continue;
			  #endif
				#endif
			//todo:do user app in flash
			adc_init();
      app_get_voltage();
			
    }
}


/*******************************************************************************
 End of File
 ******************************************************************************/
