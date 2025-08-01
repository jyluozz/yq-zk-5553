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
#include "user_led.h"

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
//#define TS_EN_DEEP_SLEEP_APP
#define TS_2G4_APP_EN_RX
#define TS_2G4_APP_EN_TX


#ifdef TS_EN_DEEP_SLEEP_APP
//#define TS_2G4_TX_RX_RUN_ON_RAM			//if need more low power
#endif

void ts800x_Set_High_Perf(uint8_t en);
void RF_2G4_PrepareStart(void);
void RF_2G4_UpdateDesc_TxPkt(void);
void RF_2G4_UpdateDesc_RxPkt(void);
void delay_us(uint32_t);
void delay_ms(uint32_t);

extern void app_set_rf_mode(uint8_t phy, uint8_t is_tx);
extern RF_2G4_PARAM_ts rf_2g4_mgr;

static uint8_t dev_addr[6];
static uint16_t freq;
static uint16_t conn_cnt = 0;

enum {
    TS_RF_RX,
    TS_RF_TX
};

uint8_t tx_ble_adv_data_buf[] = {
    //BLE ADV HDR
    0x42, 0x10,   //ADV TYPE, RFU, TX/RX ADDR, LEN = 6(DEVICE ADDR) + PAYLOAD LEN
    0x20, 0x15, 0xEB, 0x82, 0x93, 0x34,  //DEVICE ADDR

    //PAYLOAD
    0x02, 0x01, 0x06, 0x06, 0xAA, 0x78, 0x9F, 0x04, 0x43, 0x08,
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
				BLE_CONN_LED_ON();
				conn_cnt = 256;
        LOG_I("crc ok, first byte: %02x, len = %d\n", rf_2g4_mgr.autoLen_headerSign, rf_2g4_mgr.fifoLen);
				#endif
    }

}

__RAM_CODE_SECTION
void ts2G4_Tx_End_It(void)
{ //if call ts2G4_Rx_End_It when not wakeup fully, should not call LOG(@flash)
    //TODO: Custom code after TX, should NOT place huge codes here
		//LOG_I("2G4 TX ok!");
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
		#ifdef TS_2G4_TX_RX_RUN_ON_RAM	
		__enable_irq();
			
		#ifdef TS_2G4_APP_EN_RX
		ts2G4_Single_RxData((uint8_t*)rx_ble_adv_data_buf, MAX_RX_DATA_BUF_LEN , freq, 38);
		//ts2G4_Single_RxData((uint8_t*)rx_ble_adv_data_buf, MAX_RX_DATA_BUF_LEN , (1<<11)|freq, 38);		//if tate:125k		
		while(rf_2g4_mgr.status_WTR == 1)  //wait RF write ok
		{
				__WFI();
		}
		#endif	

		#ifdef TS_2G4_EN_AUTO_LEN
		rf_2g4_mgr.autoLen_headerSign = 0x42;
		ts2G4_Single_TxData((uint8_t*)tx_ble_adv_data_buf + 2, sizeof(tx_ble_adv_data_buf) - 2 , freq , 38);
		#else
		ts2G4_Single_TxData((uint8_t*)tx_ble_adv_data_buf, sizeof(tx_ble_adv_data_buf) , 62 , 38);
		#endif //TS_2G4_EN_AUTO_LEN
				
		while(rf_2g4_mgr.status_WTR == 1) 
		{
				__WFI();
		}
			
		__disable_irq();
		return 0; //0:not wakeup fully;1:wakeup fully	
		#else
		return 1; //0:not wakeup fully;1:wakeup fully
    #endif		
}
#ifndef TS_EN_DEEP_SLEEP_APP
uint32_t  counter = 0;

#endif

int main(void)
{

    SystemInit();
    SYS_WORKING_LED_INIT();
    BLE_CONN_LED_INIT();
		delay_ms(2000);
	  ts800x_Set_High_Perf(1);
    ts800x_Rf_Init();

    RF_2G4_PARAM_ts tmp_rf_cfg = {
        .channel = 64,
        .phyMode = RF_2G4_RATE_S8,  //
        .preambleLen = 10, //

        .accessCode = { 0xD6, 0xBE, 0x89, 0x8E },
        .accessLen = 4,

        .whiteEn = 0,
        .whiteInit = 37,

        .crcEn = 1,
        .crcLen = 3,
        .crcInit = 0x555555,
        .crcPoly = 0x100065b,

        .rxTimeout = 10 * 1000, // unit by us, max 64*1000 us
        .fifoLen   = RX_DATA_LEN, //max

#ifdef TS_2G4_EN_AUTO_LEN
        .autoLen_size = 8,
        .autoLen_preSize = 8,
        .autoLen_headerSign = 0x42,
#endif
    };

    ts2G4_Single_Init(&tmp_rf_cfg);

		ts800x_Rf_Set_TxPower(12); 
		freq  = 64;
		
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
				#else
				counter ++;
				if((counter & 0x7F) == 0)
				{
						SYS_WORKING_LED_BLINK();    // SOC working
				}		
				if( 0 != conn_cnt )
				{
					conn_cnt--;
					if( 0 == conn_cnt )
					{
						BLE_DISCONN_LED_OFF();
					}
				}
				#endif

			  #ifdef TS_2G4_APP_EN_RX
				app_set_rf_mode(rf_2g4_mgr.phyMode, TS_RF_RX);
        ts2G4_Single_RxData((uint8_t*)rx_ble_adv_data_buf, MAX_RX_DATA_BUF_LEN , freq, 38);
				uint32_t tm_us  = GET_CUR_TICK_US();
        while(rf_2g4_mgr.status_WTR == 1) {
            //__WFI();
					if( (GET_CUR_TICK_US()-tm_us) > 6000)
					{
						ts2G4_Single_SetIdle(); 
						break;
					}					
        }
			//	delay_ms(3);
				#endif
				
			  #ifdef TS_2G4_APP_EN_TX
				app_set_rf_mode(rf_2g4_mgr.phyMode, TS_RF_TX);
        #ifdef TS_2G4_EN_AUTO_LEN
        rf_2g4_mgr.autoLen_headerSign = 0x42;
        ts2G4_Single_TxData((uint8_t*)tx_ble_adv_data_buf + 2, sizeof(tx_ble_adv_data_buf) - 2 , freq , 38);
				#else
			  ts2G4_Single_TxData((uint8_t*)tx_ble_adv_data_buf, sizeof(tx_ble_adv_data_buf) , freq , 38);
        #endif //TS_2G4_EN_AUTO_LEN
				
        while(rf_2g4_mgr.status_WTR == 1) {
            __WFI();
        }
				//delay_ms(3);
				#endif //TS_2G4_APP_EN_TX
    }
}


/*******************************************************************************
 End of File
 ******************************************************************************/
