#ifndef __TS800X_LL_ADC_H__
#define __TS800X_LL_ADC_H__

#include "ts800x_hal_def.h"
#include "ts800x_otp_cfg.h"

// library
extern void delay_us(uint32_t us);
extern void delay_ms(uint32_t ms);
#ifndef DELAY_US
#define DELAY_US(d) delay_us(d)
#endif
#ifndef DELAY_MS
#define DELAY_MS(d) delay_ms(d)
#endif

// Calibration Method Selection
//#define ADC_StartCalibration() ADC_StartCalibrationRaw()
#define ADC_StartCalibration() ADC_StartCalibrationEx()

// 低压校准表
extern const int16_t adc_div0_offset[][16];
extern const int16_t adc_div2_offset[][16];
extern const int16_t adc_div2_offset[][16];
extern const int16_t adc_div3_offset[][16];

extern const int adc_voltoffset[][16];
extern const int16_t adc_batvoltoffset[];

// global
extern uint16_t g_adc_vbat;

#define REG_ADC_LDO_VC            *(volatile uint32_t *)(0x40080104)
#define REG_ADC_LDO_EN            *(volatile uint8_t *)(0x42002004)
#define REG_TEMPERATURE_SENSOR_EN   *(volatile uint8_t *)(0x420020E8)

#define ADC_SAMP_MAX              1024
#define ADC_DIV1_VOLT_MAX         9000
#define ADC_CALI_ZOOM             1024
#define ADC_CALI_ZOOM_SHIFT       10
#define ADC_FIX_COEF              256
#define ADC_SAMP_FILT_NUM         4     // 1/2/3/4
#define ADC_SAMP_AVG_EXT          4     // max 4

#ifdef TS_ADC_FT_VER_V02
   #define ADC_VOLT_ZOOM 1 
#else
   #define ADC_VOLT_ZOOM 10           
#endif

#ifdef TS_ADC_FT_VER_V02
   #define ADC_CALI_DIV1_DELTA_HI    0
   #define ADC_CALI_DIV1_DELTA_LO    0
   #define ADC_CALI_DIV2_DELTA_HI    0   
   #define ADC_CALI_DIV2_DELTA_LO    0 
   #define ADC_CALI_DIV3_DELTA_HI    0    
   #define ADC_CALI_DIV3_DELTA_LO    0
   #define ADC_CALI_DIV4_DELTA_HI    0
   #define ADC_CALI_DIV4_DELTA_LO    0
   #define ADC_CALI_VBAT_DELTA_HI    0
   #define ADC_CALI_VBAT_DELTA_LO    0 
#else
   #define ADC_CALI_DIV1_DELTA_HI    1422
   #define ADC_CALI_DIV1_DELTA_LO    1296
   #define ADC_CALI_DIV2_DELTA_HI    1074   
   #define ADC_CALI_DIV2_DELTA_LO    802 
   #define ADC_CALI_DIV3_DELTA_HI    882  
   #define ADC_CALI_DIV3_DELTA_LO    745    
   #define ADC_CALI_DIV4_DELTA_HI    722   
   #define ADC_CALI_DIV4_DELTA_LO    624  
   #define ADC_CALI_VBAT_DELTA_HI    859
   #define ADC_CALI_VBAT_DELTA_LO    768
#endif


/*
#define ADC_OTP_INTERNAL_RESISTANCE   REG_RD(0x1f803f6c)
#define ADC_OTP_CALI_DIV1_HIGH        REG_RD(0x1f803f3c)
#define ADC_OTP_CALI_DIV1_LOW         REG_RD(0x1f803f40)
#define ADC_OTP_CALI_DIV2_HIGH        REG_RD(0x1f803f44)
#define ADC_OTP_CALI_DIV2_LOW         REG_RD(0x1f803f48)
#define ADC_OTP_CALI_DIV3_HIGH        REG_RD(0x1f803f4c)
#define ADC_OTP_CALI_DIV3_LOW         REG_RD(0x1f803f50)
#define ADC_OTP_CALI_DIV4_HIGH        REG_RD(0x1f803f54)
#define ADC_OTP_CALI_DIV4_LOW         REG_RD(0x1f803f58)
#define ADC_OTP_CALI_VBAT_HIGH        REG_RD(0x1f803f70)
#define ADC_OTP_CALI_VBAT_LOW         REG_RD(0x1f803f74)
*/

#define ADC_OTP_INTERNAL_RESISTANCE   (g_otp_cfg.adc_res.value)
#define ADC_OTP_CALI_DIV1_HIGH        (g_otp_cfg.adc_high_div1.raw)
#define ADC_OTP_CALI_DIV1_LOW         (g_otp_cfg.adc_low_div1.raw)
#define ADC_OTP_CALI_DIV2_HIGH        (g_otp_cfg.adc_high_div2.raw)
#define ADC_OTP_CALI_DIV2_LOW         (g_otp_cfg.adc_low_div2.raw)
#define ADC_OTP_CALI_DIV3_HIGH        (g_otp_cfg.adc_high_div3.raw)
#define ADC_OTP_CALI_DIV3_LOW         (g_otp_cfg.adc_low_div3.raw)
#define ADC_OTP_CALI_DIV4_HIGH        (g_otp_cfg.adc_high_div4.raw)
#define ADC_OTP_CALI_DIV4_LOW         (g_otp_cfg.adc_low_div4.raw)
#define ADC_OTP_CALI_VBAT_HIGH        (g_otp_cfg.adc_vbat_high.raw)
#define ADC_OTP_CALI_VBAT_LOW         (g_otp_cfg.adc_vbat_low.raw)

// voltage *10
#define ADC_DIV1_VALID_MIN            0
#define ADC_DIV1_VALID_MAX            7000
#define ADC_DIV2_VALID_MIN            5500
#define ADC_DIV2_VALID_MAX            16500
#define ADC_DIV3_VALID_MIN            15000
#define ADC_DIV3_VALID_MAX            25500
#define ADC_DIV4_VALID_MIN            24500
#define ADC_DIV4_VALID_MAX            40000

// voltage *1 
#define ADC_DIV1_VOLT_VALID_MIN       (ADC_DIV1_VALID_MIN/ADC_VOLT_ZOOM)
#define ADC_DIV1_VOLT_VALID_MAX       (ADC_DIV1_VALID_MAX/ADC_VOLT_ZOOM)
#define ADC_DIV2_VOLT_VALID_MIN       (ADC_DIV2_VALID_MIN/ADC_VOLT_ZOOM)
#define ADC_DIV2_VOLT_VALID_MAX       (ADC_DIV2_VALID_MAX/ADC_VOLT_ZOOM)
#define ADC_DIV3_VOLT_VALID_MIN       (ADC_DIV3_VALID_MIN/ADC_VOLT_ZOOM)
#define ADC_DIV3_VOLT_VALID_MAX       (ADC_DIV3_VALID_MAX/ADC_VOLT_ZOOM)
#define ADC_DIV4_VOLT_VALID_MIN       (ADC_DIV4_VALID_MIN/ADC_VOLT_ZOOM)
#define ADC_DIV4_VOLT_VALID_MAX       (ADC_DIV4_VALID_MAX/ADC_VOLT_ZOOM)

#define ADC_DIV1_SAMP_VALID_MIN       (1024*ADC_DIV1_VOLT_VALID_MIN/1/900)
#define ADC_DIV1_SAMP_VALID_MAX       (1024*ADC_DIV1_VOLT_VALID_MAX/1/900)
#define ADC_DIV2_SAMP_VALID_MIN       (1024*ADC_DIV2_VOLT_VALID_MIN/2/900)
#define ADC_DIV2_SAMP_VALID_MAX       (1024*ADC_DIV2_VOLT_VALID_MAX/2/900)
#define ADC_DIV3_SAMP_VALID_MIN       (1024*ADC_DIV3_VOLT_VALID_MIN/3/900)
#define ADC_DIV3_SAMP_VALID_MAX       (1024*ADC_DIV3_VOLT_VALID_MAX/3/900)
#define ADC_DIV4_SAMP_VALID_MIN       (1024*ADC_DIV4_VOLT_VALID_MIN/4/900)
#define ADC_DIV4_SAMP_VALID_MAX       (1024*ADC_DIV4_VOLT_VALID_MAX/4/900)

#define ADC_CLK_SRC_RC24M         0
#define ADC_CLK_SRC_XT24M         1

/**
 *  @defgroup ADC_Clock_Division ADC Clock Division
*/
#define ADC_CLOCK_DIV8           0x00000003U
#define ADC_CLOCK_DIV10          0x00000004U
#define ADC_CLOCK_DIV12          0x00000005U
#define ADC_CLOCK_DIV14          0x00000006U
#define ADC_CLOCK_DIV16          0x00000007U
#define ADC_CLOCK_DIV24          0x0000000BU
#define ADC_CLOCK_DIV32          0x0000000FU

#define ADC_IT_STATUS_SAMPLE     0x00000002U
#define ADC_IT_STATUS_DMA        0x00000001U

 /**
  * @brief  driving ADC type enumeration definition
  */
 typedef enum
{
    ADC_DIVIDER_PASS,               /*!< By Pass  */
    ADC_DIVIDER_HALF,               /*!< res divider: 1/2  */
    ADC_DIVIDER_THIRD,              /*!< res divider: 1/3  */
    ADC_DIVIDER_QUARTER,            /*!< res divider: 1/4  */
} TS_LL_ADC_DIVIDER_TYPE_te;

 typedef enum
{
    ADC_CH_GPIO2,
    ADC_CH_GPIO6,
    ADC_CH_GPIO7,
    ADC_CH_GPIO10,
    ADC_CH_GPIO15,
    ADC_CH_GPIO17,
    ADC_CH_GPIO19,
    ADC_CH_GPIO21,
    ADC_CH_TEMP_SENSOR,
    ADC_CH_VBAT,
    ADC_CH_VDD,
    ADC_CH_VLDO,
    ADC_CH_NULL = 0xC,
} TS_LL_ADC_CHANNEL_TYPE_te;

typedef enum
{
    ADC_MODE_SINGLE,
    ADC_MODE_CONTINUOUS,
} TS_LL_ADC_MODE_TYPE_te;

typedef enum
{
    ADC_TRIG_SOFT,
    ADC_TRIG_PWM,
} TS_LL_ADC_TRIG_TYPE_te;

typedef enum
{
    ADC_TRIG_TIMER0,
    ADC_TRIG_TIMER1,
    ADC_TRIG_TIMER2,
    ADC_TRIG_TIMER3,
    ADC_TRIG_TIMER4,
    ADC_TRIG_TIMER5,
    ADC_TRIG_TIMER6,
    ADC_TRIG_TIMER7,
} TS_LL_ADC_TRIG_TIMER_te;

/**
  * @brief  ADC handle Structure definition
  */
typedef struct
{
    TS_LL_ADC_DIVIDER_TYPE_te   AdcDriveType;   /*!< Select ADC Driving mode, please refer to the type TS_LL_ADC_DIVIDER_TYPE_te*/
    FUNC_STATE_te               PGA_EN;
    uint32_t                    GPA_Gain;       /*!< Select ADC PGA gain:0~15 * 3dbm*/
    TS_LL_ADC_CHANNEL_TYPE_te   Vin_Sel;        /*!< Select ADC channel, please refer to the type TS_LL_ADC_CHANNEL_TYPE_te*/
    uint32_t                    Avg_Value;      /*!< Select ADC average size:0~15, avg =  Avg_value * 2*/
    TS_LL_ADC_MODE_TYPE_te      Sample_Mode;    /*!< Select ADC MODE, please refer to the type TS_LL_ADC_MODE_TYPE_te*/
    TS_LL_ADC_TRIG_TYPE_te      Trig_Mode;
    TS_LL_ADC_TRIG_TIMER_te     PWM_Timer;      /*!< Select ADC PWM trig, please refer to the type TS_LL_ADC_TRIG_TIMER_te*/
    uint32_t                    Clk_Delay;      /*!< Select ADC a:0~15,unit:clk number*/
    uint32_t                    Clk_Div;
} TS_LL_ADC_CTRL_INIT_ts;

void ts800x_LL_Adc_Init(TS_LL_ADC_CTRL_INIT_ts *ADC_Init);
void ts800x_LL_Adc_DeInit(void);
void ts800x_LL_Adc_Cmd(FUNC_STATE_te NewState);
void ts800x_LL_Adc_Soft_Start(FUNC_STATE_te NewState);
uint16_t ts800x_LL_Adc_Get_Value(void);
uint16_t ts800x_LL_Adc_Get_Voltage(void);
uint16_t ts800x_LL_Adc_Get_Voltage_Poll(void);
uint32_t ts800x_LL_Adc_Get_Sample(void);
uint32_t ts800x_LL_Adc_Get_SampleAvgexp(int exp);
uint16_t ts800x_LL_Adc_Sample_To_Voltage(uint32_t d);
void ts800x_LL_Adc_Set_Channel(TS_LL_ADC_CHANNEL_TYPE_te channel);
void ts800x_LL_Adc_TempSensor(FUNC_STATE_te NewState);
FLAG_STATE_te ts800x_LL_Adc_GetFlagStatus(uint8_t ADC_FLAG);

void ADC_WaitWorkDone(void);
void ADC_ClearFlag(uint8_t ADC_FLAG);
void ADC_ClearITPendingBit(uint8_t ADC_ITMODE);
void ADC_StartCalibrationRaw(void); //校准必须要做初始化前进行
void ADC_StartCalibrationEx(void); //校准必须要做初始化前进行
void ts800x_LL_Adc_LDOInit(void); //ADC模块单独使用时需要将LDO供电使能，与2.4G/蓝牙模块共用时无需使能
uint32_t ts800x_LL_Adc_GetRin(void); //ADC档位下并联电阻阻值
void ts800x_LL_Adc_BatUpdate(void);
uint32_t ts800x_LL_LionConv(uint32_t rdiv, uint32_t volt);//采样电压高于3.6V时，串接外部电阻得到的采样电压，换算成实际电压值。rdiv=串电阻大小(Ω)，volt=采样电压，返回值=实际电压
uint8_t ts800x_LL_Adc_Set_Busy(uint8_t busy);

void ts800x_LL_Adc_Start_IT( TS_LL_ADC_TRIG_TYPE_te mode);

#endif


