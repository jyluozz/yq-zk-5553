#ifndef __OLED_H
#define __OLED_H

#include "stdlib.h"
#include "ts800x_ll_gpio.h"
//-----------------测试LED端口定义----------------
//-----------------OLED端口定义----------------
#define OLED_RST_Clr() ts800x_LL_Gpio_Set_Output(TS_GPIO_PIN10, LOW)
#define OLED_RST_Set() ts800x_LL_Gpio_Set_Output(TS_GPIO_PIN10, HIGH)

#define OLED_DC_Clr() ts800x_LL_Gpio_Set_Output(TS_GPIO_PIN11, LOW)
#define OLED_DC_Set() ts800x_LL_Gpio_Set_Output(TS_GPIO_PIN11, HIGH)

#define OLED_CMD  0	//写命令
#define OLED_DATA 1	//写数据
#define uint8_t unsigned char
#define uint32_t unsigned int

void OLED_ClearPoint(uint8_t x, uint8_t y);
void OLED_ColorTurn(uint8_t i);
void OLED_DisplayTurn(uint8_t i);
void OLED_WR_Byte(uint8_t dat, uint8_t cmd);
void OLED_DisPlay_On(void);
void OLED_DisPlay_Off(void);
void OLED_Refresh(void);
void OLED_Clear(void);
void OLED_DrawPoint(uint8_t x, uint8_t y);
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void OLED_DrawCircle(uint8_t x, uint8_t y, uint8_t r);
void OLED_ShowChar(uint8_t x, uint8_t y, char chr, uint8_t size1);
void OLED_ShowString(uint8_t x, uint8_t y, char *chr, uint8_t size1);
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size1);
void OLED_ShowChinese(uint8_t x, uint8_t y, uint8_t num, uint8_t size1);
void OLED_ScrollDisplay(uint8_t num, uint8_t space);
void OLED_WR_BP(uint8_t x, uint8_t y);
void OLED_ShowPicture(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint8_t BMP[]);
void OLED_Init(void);
void delay_ms(uint16_t xms);

#endif