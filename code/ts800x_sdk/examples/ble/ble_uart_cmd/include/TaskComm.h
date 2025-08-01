/******************************************************************************
 * File: TaskComm.h
 * Author: Techstorm Semi Application Team
 * Overview: TaskComm head file
 *
 * Date: Created on 2024-4-15
 ******************************************************************************/
#ifndef	_TASKCOMM_H_
#define	_TASKCOMM_H_
/******************************************************************************
 Include
 ******************************************************************************/
#include "stdbool.h"

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
#define COMMAND_CTRL_HEAD                   0xD5

#define CMD_SLAVE_SET_MAC_ADDERS            0x11
#define CMD_SLAVE_SET_RUN_PARAMS            0x12
#define CMD_SLAVE_SET_ADV_DATA              0x13
#define CMD_SLAVE_SET_SCAN_RESP_DATA        0x14
#define CMD_SLAVE_SET_ADV_ENABLE_CTRL       0x15
#define CMD_SLAVE_SET_CONNECT_PARAMS        0x16
#define CMD_SLAVE_DISCONNECT                0x17
#define CMD_SLAVE_SEND_NOTIFY               0x18
#define CMD_APP_WRITE_RSP                   0x19

#define CMD_MASTER_SET_SCAN_PARAMS          0x1A
#define CMD_MASTER_SCAN_ENABLE_CTRL         0x1B
#define CMD_MASTER_CONNECT_MACADDER         0x1C 
#define CMD_MASTER_DISCONNECT               0x1D
#define CMD_MASTER_SET_CONNECT_PARAMS       0x1E
#define CMD_MASTER_WRITE_REQ                0x1F
#define CMD_MASTER_READ_REQ                 0x20
#define CMD_MASTER_READ_RSP                 0x21
#define CMD_MASTER_NOTIFY_RSP               0x22

#define CMD_ENTER_SLEEP                     0x23
#define CMD_GET_BLE_STS                     0x24
#define CMD_READ_SOFTNUM                    0x25
#define CMD_RESET_SYSTEM                    0x26

//response data
#define RSP_STATUS                          0x01
#define RSP_DATA                            0x02

//request data
#define DISCONNECT_REQ                      0x01     
#define GET_BLE_STS_REQ                     0x01
#define GET_DEV_VERSION_REQ                 0x01
#define SET_DEV_RESET_REQ                   0x01
//ble ststus
#define BLE_SLAVE_STS_RESET                 0X00
#define BLE_SLAVE_STS_ADV_STOP              0X01
#define BLE_SLAVE_STS_ADVING                0X02
#define BLE_SLAVE_STS_CONNECTED             0X03
#define BLE_SLAVE_STS_DISCONNECTED          0X04
#define BLE_MASTER_STS_RESET                0X00
#define BLE_MASTER_STS_SCAN_STOP            0X01
#define BLE_MASTER_STS_SCANING              0X02
#define BLE_MASTER_STS_CONNECTED            0X03
#define BLE_MASTER_STS_DISCONNECTED         0X04



/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
typedef enum
{
	ST_RxWait,			
	ST_Rxing,			
	ST_RxOver,			
	ST_Reset,			
}ST_COMM;

enum
{
	STR,			
    CMD,				
	LEN,				
	DAT0,				
	DAT1,				
};

typedef enum
{
	DAR_null = 0,
	DAR_Success = 1,				
	DAR_OtherErr = 2,			
}DAR_STATUS;

typedef struct __attribute__((packed))
{
	bool 		Sta;											
	uint16_t	Len;												
	uint16_t	Addr;										
	uint8_t		Buff[200+20];					
}S_UartServer;
/******************************************************************************
 Provide External Variable Definition
 ******************************************************************************/
extern S_UartServer gs_UartServer_Rx;	
extern S_UartServer gs_UartServer_Tx;
extern S_UartServer gs_Server_Ble_Rd;
/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
void taskComm_ReverseData(uint8_t *pData, uint8_t len);
void taskComm_DataToUart(uint8_t cmd, const uint8_t *data, uint16_t len);
void taskComm_TimeInit(void);
void taskComm_Run(void);
uint8_t taskComm_SumData(const uint8_t *pDest, uint8_t len);
void taskComm_BleStsUpdate(void);

#endif
