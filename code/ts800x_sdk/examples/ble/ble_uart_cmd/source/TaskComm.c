/******************************************************************************
 * @file:   TaskComm.c
 * @author: Techstorm Semi Application Team
 * @brief:  task command source file
 *
 * @date:   Created on 2025-4-15
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_simple_profile.h"
#include "roles/ts_ble_slave.h"
#include "log.h"
#include "TaskComm.h"
#include "ts800x_ll_timer.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"
#include "ts800x_sleep.h"
#include "uart_server.h"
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



/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef	 struct
{
	bool 		Sta;				
	uint8_t		Buff[20];	
}__attribute__((packed)) S_report;
S_report    Frame_Report;
/******************************************************************************
 Local Const Definition
 ******************************************************************************/
const uint8_t defult_addr_FF[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,};
const uint8_t defult_addr_00[6] = {0x00,0x00,0x00,0x00,0x00,0x00,};
/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
uint8_t     g_ucaSlaveConnAddr[6];
uint8_t     g_ucaMasterConnAddr[6];
ST_COMM 	g_ComSta;					//the status of uart com
uint16_t	g_ComTmr;					//Timeout timer for uart

S_UartServer gs_UartServer_Rx;			//the uart struct for Rx
S_UartServer gs_UartServer_Tx;
S_UartServer gs_Server_Ble_Rd;

/* Advertising data info */
BLE_AD_ts   _AdvData[10] =  {NULL};
uint8_t     _AdvData_array[10][28];

/* Scan response data info */
BLE_AD_ts   _ScanResData[10] ={NULL};
uint8_t     _ScanResData_array[10][28];

uint32_t	counter;
uint32_t	goto_sleep_flag;
uint32_t	sleep_wakeup_flag;

extern TS_HAL_UART_HANDLE_ts UART_Config;
extern uint8_t uart_byte_rcv;
TIMER_TypeDef TIMER5_Config;

//static bool timer_task = false;
bool gf_rpResetCmd = false;
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
void uart_report_FIFOtransfer(void);
static void rp_device_resetInfo(void);
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/*******************************************************************************
function:	void taskComm_TimeInit(void)
param:  void
return:  void
explain:  
*******************************************************************************/
void taskComm_TimeInit(void)
{
    counter = 0;
    goto_sleep_flag = 0;
    Frame_Report.Sta = false;
    sleep_wakeup_flag =0;
    gf_rpResetCmd = false;
}
/*******************************************************************************
function:	void task_timer(void)
param:  void
return:  void
explain:  task timer function
*******************************************************************************/
void task_timer(void)
{
    counter++; 
    if((counter & 0xFF) == 0)//255 number cycle----20ms
    {
        taskComm_Run();
        uart_report_FIFOtransfer();
        rp_device_resetInfo();
    }
}
/*******************************************************************************
function:	void taskComm_ReverseData(uint8_t *pData, uint8_t len)
param:  *buf  command buffer
        len  command length
return:  void
explain:Little-endian switching
*******************************************************************************/
void taskComm_ReverseData(uint8_t *pData, uint8_t len)
{
    uint8_t i, j, temp;
    j = len - 1;
    len >>= 1;
    for (i = 0; i < len; i++, j--)
    {
        temp = pData[i];
        pData[i] = pData[j];
        pData[j] = temp;
    }
}

/*******************************************************************************
function:	bool Check_Frame(uint8_t *buf, uint8_t len)
param:  *buf  command buffer
        len  command length
return:  bool true or false
explain:  verify command check sum function
*******************************************************************************/
bool Check_Frame(uint8_t *buf, uint8_t len)
{
    uint8_t i, sum = 0;
    for (i = 0; i < len; i++)
    {
        sum += buf[i];
    }
    sum = ~sum;
    LOG_I("sum:%X", sum);
    return (sum == buf[i]);
}
/*******************************************************************************
function:	uint8_t taskComm_SumData(const uint8_t *pDest, uint8_t len)
param:  pDest  command buffer
        len  command length
return:  uint8_t
explain:  UART Command sum function
*******************************************************************************/
uint8_t taskComm_SumData(const uint8_t *pDest, uint8_t len)
{
    uint8_t sum = 0;
    while (len--)
    {
        sum += *pDest;
        pDest++;
    }
    return ~sum;
}
/*******************************************************************************
function:	Analyse Frame
param:*UartServerRx:uart struct
return: bool
explain:  UART Command process function
*******************************************************************************/
void Analyse_ComFrame(S_UartServer *UartServerRx)
{
    uint8_t i, len, addr, frameLen;
    DAR_STATUS status = DAR_OtherErr;
    uint8_t need_responses = 0;
    uint8_t mac_addr[6];

    frameLen = UartServerRx->Buff[LEN];
    if (true != Check_Frame(UartServerRx->Buff, frameLen + 3)) // Chek sum
    {
        return;
    }
    switch (UartServerRx->Buff[CMD])
    {
    case CMD_SLAVE_SET_MAC_ADDERS:
        LOG_I("--- CMD 0x11 to Set  MAC Address---");
        {
            status = DAR_Success;
            need_responses = 0x01; 
            if (frameLen != 0x06)//6 bytes mac addr
            {
                status = DAR_OtherErr;
            }
            else
            {
                i = 0; 
                if (SLAVE_ADVING == uartServer_SlaveGetSts())
                {
                    i = 1;
                    tsBleSlave_Set_AdvEnable(false);
                }
                memcpy(mac_addr, &UartServerRx->Buff[DAT0], 6);
                LOG_I("set mac_addr:%x:%x:%x:%x:%x:%x", *mac_addr, *(mac_addr + 1), *(mac_addr + 2), *(mac_addr + 3), *(mac_addr + 4), *(mac_addr + 5));
                if ((memcmp(mac_addr, defult_addr_FF, 6)) && (memcmp(mac_addr, defult_addr_00, 6)))
                {
                    taskComm_ReverseData(mac_addr, 6);
                    tsBle_Set_MacAddr(0, mac_addr);
                    tsBle_Get_MacAddr(0, &UartServerRx->Buff[DAT0]);
                }
                if (1 == i)
                {
                    if ((_AdvData[0].data_len != NULL) || (_ScanResData[0].data_len != NULL))
                    {
                        tsBleSlave_Set_AdvEnable(true);
                    }
                }
                if (0 != memcmp(&UartServerRx->Buff[DAT0], mac_addr, 6))
                {
                    status = DAR_OtherErr;
                }
            }
        }
        break;
    case CMD_SLAVE_SET_RUN_PARAMS:
        LOG_I("--- CMD 0x12 to Set Slave Power and AdvInterval---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen != 0x03)
            {
                status = DAR_OtherErr;
            }
            else
            {
                i = 0;
                if (SLAVE_ADVING == uartServer_SlaveGetSts())
                {
                    i = 1;
                    tsBleSlave_Set_AdvEnable(false);
                }

                uint8_t power = UartServerRx->Buff[DAT0];
                if (0x0A >= power)
                {
                    if (0 != tsBle_Set_TxPower(power))
                        status = DAR_OtherErr;
                    LOG_I("set power:%d", power);
                }
                else 
                    status = DAR_OtherErr;

                uint16_t Interval = UartServerRx->Buff[DAT1] | UartServerRx->Buff[DAT1 + 1] << 8;
                if (Interval <= 0x1F40) // 5s
                {
                    tsBleSlave_Set_AdvInterval(Interval, Interval + 10);
                    LOG_I("set AdvInterval:%d", Interval);
                }
                else 
                    status = DAR_OtherErr;
                if (1 == i)
                {
                    if ((_AdvData[0].data_len != NULL) || (_ScanResData[0].data_len != NULL))
                    {
                        tsBleSlave_Set_AdvEnable(true);
                    }
                }
            }
        }
        break;
    case CMD_SLAVE_SET_ADV_DATA:
        LOG_I("--- CMD 0x13 to Set Slave AdvData---");
        {
            status = DAR_Success;
            need_responses = 0x01;
            if (frameLen > 0x1f)
            {
                status = DAR_OtherErr;
            }
            else
            {
                if (0X00 == frameLen)
                {
                    i = 0;
                    _AdvData[0].data_len = NULL;
                }
                else if (0X03 > frameLen)
                {
                    status = DAR_OtherErr;
                    break;
                }
                else
                {
                    len = 0;
                    addr = 0;
                    for (i = 0; i < 10; i++) // 预解析
                    {
                        len = UartServerRx->Buff[DAT0 + addr];
                        addr += (len + 1);
                        if (addr == frameLen)
                        {
                            break;
                        }
                        if (addr > frameLen)
                        {
                            i = 11;
                            break;
                        }
                    }
                    if (i >= 10)
                    {
                        status = DAR_OtherErr;
                        break;
                    }

                    len = 0;
                    addr = 0;
                    for (i = 0; i < 10; i++)
                    {
                        len = UartServerRx->Buff[DAT0 + addr];
                        _AdvData[i].data_len = len - 1;
                        _AdvData[i].type = UartServerRx->Buff[DAT0 + addr + 1];
                        memcpy(_AdvData_array[i], &UartServerRx->Buff[DAT0 + addr + 2], _AdvData[i].data_len);
                        _AdvData[i].data = _AdvData_array[i];
                        addr += (len + 1);
                        LOG_I("num:%d;type:%x;len:%d", i, _AdvData[i].type, _AdvData[i].data_len);
                        if (addr == frameLen)
                        {
                            i++;
                            break;
                        }
                    }
                }

                int flag = 0;
                if (SLAVE_ADVING == uartServer_SlaveGetSts())
                {
                    flag = 1;
                    tsBleSlave_Set_AdvEnable(false);
                }
                LOG_I("tsBleSlave_Set_AdvData");
                tsBleSlave_Set_AdvData((BLE_AD_ts *)_AdvData, i);

                if (1 == flag)
                {
                    if ((_AdvData[0].data_len != NULL) || (_ScanResData[0].data_len != NULL))
                    {
                        tsBleSlave_Set_AdvEnable(true);
                    }
                }
            }
        }
        break;
    case CMD_SLAVE_SET_SCAN_RESP_DATA:
        LOG_I("--- CMD 0x14 to Set Slave ScanResData---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen > 0x1f)
            {
                status = DAR_OtherErr;
            }
            else
            {
                if (0X00 == frameLen)
                {
                    i = 0;
                    _ScanResData[0].data_len = NULL;
                }
                else if (0X03 > frameLen)
                {
                    status = DAR_OtherErr;
                    break;
                }
                else
                {
                    len = 0;
                    addr = 0;
                    for (i = 0; i < 10; i++) // 预解析
                    {
                        len = UartServerRx->Buff[DAT0 + addr];
                        addr += (len + 1);
                        if (addr == frameLen)
                        {
                            break;
                        }
                        if (addr > frameLen)
                        {
                            i = 11;
                            break;
                        }
                    }
                    if (i >= 10)
                    {
                        status = DAR_OtherErr;
                        break;
                    }
                    len = 0;
                    addr = 0;
                    for (i = 0; i < 10; i++)
                    {
                        len = UartServerRx->Buff[DAT0 + addr];
                        _ScanResData[i].data_len = len - 1;
                        _ScanResData[i].type = UartServerRx->Buff[DAT0 + addr + 1];
                        memcpy(_ScanResData_array[i], &UartServerRx->Buff[DAT0 + addr + 2], _ScanResData[i].data_len);
                        _ScanResData[i].data = _ScanResData_array[i];
                        addr += (len + 1);
                        LOG_I("num:%d;type:%x;len:%d", i, _ScanResData[i].type, _ScanResData[i].data_len);
                        if (addr == frameLen)
                        {
                            i++;
                            break;
                        }
                    }
                }

                int flag = 0;
                if (SLAVE_ADVING == uartServer_SlaveGetSts())
                {
                    flag = 1;
                    tsBleSlave_Set_AdvEnable(false);
                }

                tsBleSlave_Set_AdvScanRspData((BLE_AD_ts *)_ScanResData, i);

                if (1 == flag)
                {
                    if ((_AdvData[0].data_len != NULL) || (_ScanResData[0].data_len != NULL))
                    {
                        tsBleSlave_Set_AdvEnable(true);
                    }
                }
            }
        }
        break;
    case CMD_SLAVE_SET_ADV_ENABLE_CTRL: 
        LOG_I("--- CMD 0x15 to Set Slave Adv Enable/Disable---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen != 0x01||((0x01 != UartServerRx->Buff[DAT0])&&(0x00 != UartServerRx->Buff[DAT0])))
            {
                status = DAR_OtherErr;
            }
            else
            {
                uint8_t adv_ctrl = UartServerRx->Buff[DAT0];
                if (adv_ctrl)
                {
                    if (((_AdvData[0].data_len != NULL) || (_ScanResData[0].data_len != NULL)) && (SLAVE_CONNECTED != uartServer_SlaveGetSts()) && (MASTER_SACNING != uartServer_MasterGetSts()))
                    {
                        tsBleSlave_Set_AdvEnable(true);
                    }
                    else
                    {
                        status = DAR_OtherErr;
                    }
                }
                else
                {
                    tsBleSlave_Set_AdvEnable(false);
                }
            }
        }
        break;
    case CMD_SLAVE_SET_CONNECT_PARAMS:
        LOG_I("--- CMD 0x16 to Set Slave Connect Paramenters---");
        {
            status = DAR_Success;
            BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
            need_responses = RSP_STATUS;
            if (frameLen != 0x06)
            {
                LOG_I("data len error!");
                status = DAR_OtherErr;
            }
            else if (0 != tsBle_Get_ConnParam(uartServer_SlaveGetConnectHandle(), &conn_get_param))
            {
                LOG_I("disconnect ing...");
                status = DAR_OtherErr;
            }
            else
            {
                BLE_CONN_PARAM_ts conn_param = {
                    .intervalMin = UartServerRx->Buff[DAT0] | UartServerRx->Buff[DAT1] << 8,
                    .intervalMax = (UartServerRx->Buff[DAT0] | UartServerRx->Buff[DAT1] << 8),
                    .latency = UartServerRx->Buff[DAT1 + 1] | UartServerRx->Buff[DAT1 + 2] << 8,
                    .timeout = UartServerRx->Buff[DAT1 + 3] | UartServerRx->Buff[DAT1 + 4] << 8,
                };
                uint32_t hand = uartServer_SlaveGetConnectHandle();
                int ret = tsBle_Update_ConnParam(hand, &conn_param);
                if (0 == ret)
                {
                    LOG_I("update ble connect parameters!");
                    LOG_I("intervalMin:%d;intervalMax:%d;latency:%d;timeout:%d",
                                conn_param.intervalMin, conn_param.intervalMax, conn_param.latency, conn_param.timeout);
                }
                else
                {
                    status = DAR_OtherErr;
                }
            }
        }
        break;
    case CMD_SLAVE_DISCONNECT:
        LOG_I("--- CMD 0x17 to Slave disconnect ---");
        {
            status = DAR_Success;
            need_responses = 0x01; 
            if (frameLen != 1 || (DISCONNECT_REQ != UartServerRx->Buff[DAT0]))
            {
                status = DAR_OtherErr;
            }
            else if (SLAVE_CONNECTED == uartServer_SlaveGetSts())
            {
                tsBle_TerminateConnection(uartServer_SlaveGetConnectHandle(), BT_ERR_REMOTE_USER_TERM_CONN);
            }
            else
            {
                status = DAR_null;
            }
        }
        break;
    case CMD_SLAVE_SEND_NOTIFY:
        LOG_I("--- CMD 0x18 to Slave send notify ---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if ((SLAVE_CONNECTED != uartServer_SlaveGetSts()) || (false == uartServer_SlaveIsNotifyEnable()))
            {
                status = DAR_OtherErr;
            }
            uartServer_SlaveSendNotify(&UartServerRx->Buff[DAT0], frameLen);
        }
        break;
    case CMD_MASTER_SET_SCAN_PARAMS:
        LOG_I("--- CMD 0x1A to master set scan params---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen != 0x04)
            {
                LOG_I("data len error!");
                status = DAR_OtherErr;
            }
            else
            {
                i = 0;
                if (MASTER_SACNING == uartServer_MasterGetSts())
                {
                    i = 1;
                    uartServer_MasterScanEnableCtrl(false);
                }
                uint16_t interval = UartServerRx->Buff[DAT0] | UartServerRx->Buff[DAT1] << 8;
                uint16_t window = UartServerRx->Buff[DAT1 + 1] | UartServerRx->Buff[DAT1 + 2] << 8;
                LOG_I("set scan interval:%d,windoe:%d",interval,window);
                uartServer_MasterSetScanParams(interval, window);
                if (1 == i)
                {
                    uartServer_MasterScanEnableCtrl(true);
                }
            }
        }
        break;
    case CMD_MASTER_SCAN_ENABLE_CTRL: //
        LOG_I("--- CMD 0x1B to Ctrl Scan Enable/Disable---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if ((frameLen != 0x01) || ((0x01 != UartServerRx->Buff[DAT0]) && (0x00 != UartServerRx->Buff[DAT0])))
                status = DAR_OtherErr;
            else
            {
                if (UartServerRx->Buff[DAT0])
                {
                    if ((SLAVE_ADVING != uartServer_SlaveGetSts()) && (MASTER_CONNECTED != uartServer_MasterGetSts()))
                        uartServer_MasterScanEnableCtrl(true);
                    else
                        status = DAR_OtherErr;
                }
                else
                    uartServer_MasterScanEnableCtrl(false);
            }
        }
        break;
    case CMD_MASTER_CONNECT_MACADDER:
        LOG_I("--- CMD 0x1C master to connect target mac adders ---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen != 0x07 || (SLAVE_ADVING == uartServer_SlaveGetSts()))
            {
                status = DAR_OtherErr;
            }
            else
            {
                BLE_ADDR_ts target_addr = {0};
                memcpy((uint8_t *)&target_addr, (uint8_t *)&UartServerRx->Buff[DAT0], sizeof(BLE_ADDR_ts));
                memcpy(&g_ucaMasterConnAddr, &UartServerRx->Buff[DAT0 + 1], MAC_NUM);
                if ((memcmp(&(target_addr.addr.val[0]), defult_addr_FF, MAC_NUM)) && (memcmp(&target_addr.addr.val[0], defult_addr_00, MAC_NUM)))
                {
                    uartServer_MasterConnect(&target_addr);
                    taskComm_ReverseData(&target_addr.addr.val[0], MAC_NUM);
                    LOG_I("set mac_addr:%x:%x:%x:%x:%x:%x", target_addr.addr.val[0], target_addr.addr.val[1], target_addr.addr.val[2], target_addr.addr.val[3], target_addr.addr.val[4], target_addr.addr.val[5]);
                }
            }
        }
        break;
    case CMD_MASTER_DISCONNECT:
        LOG_I("--- CMD 0x1D to Master Disconnect ---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen != 1 || (DISCONNECT_REQ != UartServerRx->Buff[DAT0]))
            {
                status = DAR_OtherErr;
            }
            else if (MASTER_CONNECTED == uartServer_MasterGetSts())
            {
                tsBle_TerminateConnection(uartServer_MasterGetConnectHandle(), BT_ERR_REMOTE_USER_TERM_CONN);
            }
            else
            {
                status = DAR_null;
            }
        }
        break;
    case CMD_MASTER_SET_CONNECT_PARAMS:
        LOG_I("--- CMD 0x1E to Master set scan params---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (frameLen != 0x06)
            {
                LOG_I("data len error!");
                status = DAR_OtherErr;
            }
            else if (MASTER_CONNECTED == uartServer_MasterGetSts())
            {
                uint16_t intervalMin = UartServerRx->Buff[DAT0] | UartServerRx->Buff[DAT1] << 8;
                uint16_t intervalMax = (UartServerRx->Buff[DAT0] | UartServerRx->Buff[DAT1] << 8) + 50;
                uint16_t latency = UartServerRx->Buff[DAT1 + 1] | UartServerRx->Buff[DAT1 + 2] << 8;
                uint16_t timeout = UartServerRx->Buff[DAT1 + 3] | UartServerRx->Buff[DAT1 + 4] << 8;
                LOG_I("intervalMin:%d;intervalMax:%d;latency:%d;timeout:%d",intervalMin, intervalMax, latency, timeout);
                uartServer_MasterSetConnParams(intervalMin, intervalMax, latency, timeout);
            }
        }
        break;
    case CMD_MASTER_WRITE_REQ:
        LOG_I("--- CMD 0x1F to Master write to slave ---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if (MASTER_CONNECTED != uartServer_MasterGetSts())
            {
                status = DAR_OtherErr;
            }
            uartServer_MasterSvcWriteNotRes(&UartServerRx->Buff[DAT0], frameLen);
        }
        break;
    case CMD_MASTER_READ_REQ:
        LOG_I("--- CMD 0x20 to Master read from slave ---");
        {
            status = DAR_Success;
            need_responses = RSP_STATUS;
            if ((frameLen != 0x01) || ((0x01 != UartServerRx->Buff[DAT0]) && (0x00 != UartServerRx->Buff[DAT0])))
                status = DAR_OtherErr;
            else if (MASTER_CONNECTED != uartServer_MasterGetSts())
            {
                status = DAR_OtherErr;
            }
            uartServer_MasterSvcRead();
        }
        break;
    // case CMD_ENTER_SLEEP:
    //     LOG_I("--- CMD 0x23 to Enter Sleep ---");
    //     {
    //         status = DAR_Success;
    //         need_responses = RSP_STATUS;
    //         if ((frameLen != 1) || (UartServerRx->Buff[DAT0] != 1))
    //         {
    //             status = DAR_OtherErr;
    //         }
    //         else
    //         {
    //             goto_sleep_flag = 0x55AAAA55;
    //         }
    //     }
    //     break;
    case CMD_GET_BLE_STS:
        LOG_I("--- CMD 0x24 to Get Master And Slave BLE State ---");
        {
			if ((frameLen != 1) || (GET_BLE_STS_REQ != UartServerRx->Buff[DAT0]))
            {
                need_responses = RSP_STATUS;
                status = DAR_OtherErr;
            }
            else
            {
                taskComm_BleStsUpdate();
            }
        }
        break;
    case CMD_READ_SOFTNUM:
        LOG_I("--- CMD 0x25 to Get System Info ---");
        {
            need_responses = RSP_DATA;
            if ((frameLen != 1) || (GET_DEV_VERSION_REQ != UartServerRx->Buff[DAT0]))
            {
                status = DAR_OtherErr;
            }
            else
            {
                UartServerRx->Buff[DAT0] = 0x07;
                UartServerRx->Buff[DAT1] = 0x00;
                UartServerRx->Buff[LEN] = 2;
            }
        }
        break;
    case CMD_RESET_SYSTEM:
        LOG_I("--- CMD 0x26 to Reset System ---");
        {
            need_responses = RSP_STATUS;
            if ((frameLen != 1) || (SET_DEV_RESET_REQ != UartServerRx->Buff[DAT0]))
            {
                status = DAR_OtherErr;
            }
            else
            {
                REG_WRT(0x40000008, 1); // reset system
                __WFI();
                status = DAR_Success;
            }
        }
        break;
    default:
    break;
    }

    if (RSP_STATUS == need_responses)
    {
        gs_UartServer_Tx.Buff[STR] = COMMAND_CTRL_HEAD;
        gs_UartServer_Tx.Buff[CMD] = UartServerRx->Buff[CMD];
        gs_UartServer_Tx.Buff[2] = status;
        gs_UartServer_Tx.Buff[3] = taskComm_SumData(&gs_UartServer_Tx.Buff[STR], 3);
        gs_UartServer_Tx.Buff[4] = 0xAA;
        gs_UartServer_Tx.Len = 5;
        ts800x_HAL_Uart_IT_Transmit(&UART_Config, gs_UartServer_Tx.Buff, gs_UartServer_Tx.Len);
        uint32_t sta = system_Enter_Critical();
        gs_UartServer_Tx.Sta = true;
        system_Exit_Critical(sta);
    }
    else if (RSP_DATA == need_responses)
    {
        gs_UartServer_Tx.Buff[CMD]=UartServerRx->Buff[CMD];
        frameLen = UartServerRx->Buff[LEN];
        gs_UartServer_Tx.Buff[STR] = COMMAND_CTRL_HEAD;
        memcpy(&gs_UartServer_Tx.Buff[LEN], &UartServerRx->Buff[DAT0], frameLen);
        gs_UartServer_Tx.Buff[frameLen + 2] = taskComm_SumData(&gs_UartServer_Tx.Buff[CMD], 2 + frameLen);
        gs_UartServer_Tx.Buff[frameLen + 3] = 0xAA;
        gs_UartServer_Tx.Len = frameLen + 4;
        ts800x_HAL_Uart_IT_Transmit(&UART_Config, gs_UartServer_Tx.Buff, gs_UartServer_Tx.Len);
        uint32_t sta = system_Enter_Critical();
        gs_UartServer_Tx.Sta = true;
        system_Exit_Critical(sta);
    }
}
/*******************************************************************************
function:	void taskComm_Run(void)
param:
return: 
explain:  forward the peer data to the UART
*******************************************************************************/
void taskComm_DataToUart(uint8_t cmd, const uint8_t *data, uint16_t len)
{
    if(gs_UartServer_Tx.Sta == false)
    {
        gs_UartServer_Tx.Buff[STR] = COMMAND_CTRL_HEAD;
        gs_UartServer_Tx.Buff[CMD] = cmd;
        gs_UartServer_Tx.Buff[LEN] = len;
        memcpy(&gs_UartServer_Tx.Buff[DAT0],data,len);
        gs_UartServer_Tx.Buff[DAT0+len] = taskComm_SumData(&gs_UartServer_Tx.Buff[CMD], DAT0+len);		
        gs_UartServer_Tx.Buff[DAT0+len+1] = 0xAA;	
        gs_UartServer_Tx.Len = DAT0+len+2;
        gs_UartServer_Tx.Sta = true;
        ts800x_HAL_Uart_IT_Transmit(&UART_Config, gs_UartServer_Tx.Buff, gs_UartServer_Tx.Len);
    }
    else
    {
        memcpy(&gs_Server_Ble_Rd.Buff,data,len); 
        gs_Server_Ble_Rd.Len = len;
        gs_Server_Ble_Rd.Sta = true;
    }
}

/*******************************************************************************
function:	void taskComm_Run(void)
param: 
return: 
explain:  command process entry and sleep process
*******************************************************************************/
#define UART_SERVER_TIMEOUT 10                  // timer units: ms
#define C_RecvGap (30000 / UART_SERVER_TIMEOUT) // Receive frame timeout
#define C_ByteGap (500 / UART_SERVER_TIMEOUT)   // Receive byte timeout
void taskComm_Run(void)
{
    if (gs_UartServer_Rx.Sta == true)
    {
        Analyse_ComFrame(&gs_UartServer_Rx);
        gs_UartServer_Rx.Sta = false;
    }
    g_ComTmr++;
    if (g_ComSta == ST_Rxing)
    {
        if (g_ComTmr > C_ByteGap) // timeout
        {
            g_ComSta = ST_RxWait;
            LOG_I("rx timeout");
        }
    }
    else
    {
        g_ComTmr = 0;
    }
    if (sleep_wakeup_flag == 0xAA5555AA)
    {
        sleep_wakeup_flag = 0;
        ts800x_HAL_Uart_IT_Receive(&UART_Config, &uart_byte_rcv, 1);
    }
    if (goto_sleep_flag == 0x55AAAA55)
    {
        if (true != gs_UartServer_Tx.Sta)
        {
            TS800X_SLEEP_FLAG_SET();
            goto_sleep_flag = 0;
        }
    }
}

void taskComm_BleStsUpdate(void)
{
    Frame_Report.Buff[CMD] = CMD_GET_BLE_STS;
    Frame_Report.Buff[STR] = COMMAND_CTRL_HEAD;
    switch (uartServer_SlaveGetSts())
    {
    case SLAVE_NULL:
        Frame_Report.Buff[LEN] = BLE_SLAVE_STS_RESET;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0]);
        break;
    case SLAVE_ADV_STOP:
        Frame_Report.Buff[LEN] = BLE_SLAVE_STS_ADV_STOP;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0]);
        break;
    case SLAVE_ADVING:
        Frame_Report.Buff[LEN] = BLE_SLAVE_STS_ADVING;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0]);
        break;
    case SLAVE_CONNECTED:
        Frame_Report.Buff[LEN] = BLE_SLAVE_STS_CONNECTED;
        memcpy(&Frame_Report.Buff[DAT0], g_ucaSlaveConnAddr, MAC_NUM);
        break;
    case SLAVE_DISCONNECTED:
        Frame_Report.Buff[LEN] = BLE_SLAVE_STS_DISCONNECTED;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0]);
        break;
    default:
        break;
    }
    switch (uartServer_MasterGetSts())
    {
    case MASTER_NULL:
        Frame_Report.Buff[DAT0 + 6] = BLE_MASTER_STS_RESET;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0 + 7]);
        break;
    case MASTER_SACN_STOP:
        Frame_Report.Buff[DAT0 + 6] = BLE_MASTER_STS_SCAN_STOP;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0 + 7]);
        break;
    case MASTER_SACNING:
        Frame_Report.Buff[DAT0 + 6] = BLE_MASTER_STS_SCANING;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0 + 7]);
        break;
    case SLAVE_CONNECTED:
        Frame_Report.Buff[DAT0 + 6] = BLE_MASTER_STS_CONNECTED;
        memcpy(&Frame_Report.Buff[DAT0 + 7], g_ucaMasterConnAddr, MAC_NUM);
        break;
    case MASTER_DISCONNECTED:
        Frame_Report.Buff[DAT0 + 6] = BLE_MASTER_STS_DISCONNECTED;
        tsBle_Get_MacAddr(BT_ADDR_LE_PUBLIC, &Frame_Report.Buff[DAT0 + 7]);
        break;
    default:
        break;
    }
    Frame_Report.Buff[16] = taskComm_SumData(&Frame_Report.Buff[CMD], 16);
    Frame_Report.Buff[17] = 0xAA;
    Frame_Report.Sta = true;
}
/*******************************************************************************
function:	report fifo operate
param: null
explain:  every 20ms will be called
*******************************************************************************/
void uart_report_FIFOtransfer(void)
{
    if ((gs_UartServer_Tx.Sta != true) && (Frame_Report.Sta == true))
    {
        memcpy(gs_UartServer_Tx.Buff, Frame_Report.Buff, 18);
        gs_UartServer_Tx.Len = 18;
        ts800x_HAL_Uart_IT_Transmit(&UART_Config, gs_UartServer_Tx.Buff, gs_UartServer_Tx.Len);
        gs_UartServer_Tx.Sta = true;
        Frame_Report.Sta = false;
    }
}

/*******************************************************************************
function:	rp_device_resetInfo
param:
explain:  Device reset Information
*******************************************************************************/
static void rp_device_resetInfo(void)
{
    if (true == gf_rpResetCmd)
        return;

    if (true != gs_UartServer_Tx.Sta)
    {
        taskComm_BleStsUpdate();
        gf_rpResetCmd = true;
    }
}