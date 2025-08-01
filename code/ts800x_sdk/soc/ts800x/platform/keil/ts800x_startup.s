;/**************************************************************************//**
; * @file     startup_ARMCM0plus.s
; * @brief    CMSIS Core Device Startup File for
; *           ARMCM0plus Device
; * @version  V1.0.1
; * @date     23. July 2019
; ******************************************************************************/
;/*
; * Copyright (c) 2009-2019 Arm Limited. All rights reserved.
; *
; * SPDX-License-Identifier: Apache-2.0
; *
; * Licensed under the Apache License, Version 2.0 (the License); you may
; * not use this file except in compliance with the License.
; * You may obtain a copy of the License at
; *
; * www.apache.org/licenses/LICENSE-2.0
; *
; * Unless required by applicable law or agreed to in writing, software
; * distributed under the License is distributed on an AS IS BASIS, WITHOUT
; * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
; * See the License for the specific language governing permissions and
; * limitations under the License.
; */

;//-------- <<< Use Configuration Wizard in Context Menu >>> ------------------


;<h> Stack Configuration
;  <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
;</h>

Stack_Size      EQU      0x00000600

                AREA     STACK, NOINIT, READWRITE, ALIGN=3
__stack_limit
Stack_Mem       SPACE    Stack_Size
__initial_sp


;<h> Heap Configuration
;  <o> Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
;</h>

Heap_Size       EQU      0x00000000

                IF       Heap_Size != 0                      ; Heap is provided
                AREA     HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE    Heap_Size
__heap_limit
                ENDIF


                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset

                AREA     RESET, DATA, READONLY
                EXPORT   __Vectors
                EXPORT   __Vectors_End
                EXPORT   __Vectors_Size

__Vectors       DCD      __initial_sp                        ;     Top of Stack
                DCD      Reset_Handler                       ;     Reset Handler
                DCD      NMI_Handler                         ; -14 NMI Handler
                DCD      HardFault_Handler                   ; -13 Hard Fault Handler
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      SVC_Handler                         ;  -5 SVCall Handler
                DCD      0                                   ;     Reserved
                DCD      0                                   ;     Reserved
                DCD      PendSV_Handler                      ;  -2 PendSV Handler
                DCD      SysTick_Handler                     ;  -1 SysTick Handler

                ; Interrupts
                DCD      WDT_Handler                         ;   0 Interrupt 0
                DCD      Interrupt1_Handler                  ;   1 Interrupt 1
                DCD      RADIO_DMA_Handler                   ;   2 Interrupt 2
                DCD      RADIO_TICK_Handler                  ;   3 Interrupt 3
                DCD      Interrupt4_Handler                  ;   4 Interrupt 4
                DCD      Interrupt5_Handler                  ;   5 Interrupt 5
                DCD      Interrupt6_Handler                  ;   6 Interrupt 6
                DCD      ADC_Handler                         ;   7 Interrupt 7
                DCD      UART0_Handler                       ;   8 Interrupt 8
                DCD      UART1_Handler                       ;   9 Interrupt 9
                DCD      SPIM0_Handler                       ;   10 Interrupt 10
                DCD      SPIM1_Handler                       ;   11 Interrupt 11
                DCD      I2C0_Handler                        ;   12 Interrupt 12
                DCD      Interrupt13_Handler                 ;   13 Interrupt 13
                DCD      SPIS0_Handler                       ;   14 Interrupt 14
                DCD      USB_Handler                         ;   15 Interrupt 15
                DCD      GPIO_Handler                        ;   16 Interrupt 16
                DCD      QDEC_Handler                        ;   17 Interrupt 17
                DCD      AES_Handler                         ;   18 Interrupt 18
                DCD      CAPTURE_Handler                     ;   19 Interrupt 19
                DCD      CLKCAL_Handler                      ;   20 Interrupt 20
                DCD      RTC_Handler                         ;   21 Interrupt 21
                DCD      SDMA_Handler                        ;   22 Interrupt 22
                DCD      Interrupt23_Handler                 ;   23 Interrupt 23
                DCD      TIMER0_Handler                       ;   24 Interrupt 24
                DCD      TIMER1_Handler                       ;   25 Interrupt 25
                DCD      TIMER2_Handler                       ;   26 Interrupt 26
                DCD      TIMER3_Handler                       ;   27 Interrupt 27
                DCD      TIMER4_Handler                       ;   28 Interrupt 28
                DCD      TIMER5_Handler                       ;   29 Interrupt 29
                DCD      TIMER6_Handler                       ;   30 Interrupt 30
                DCD      TIMER7_Handler                       ;   31 Interrupt 31
__Vectors_End
__Vectors_Size  EQU      __Vectors_End - __Vectors


                AREA     |.text|, CODE, READONLY

; Reset Handler

Reset_Handler   PROC
                EXPORT   Reset_Handler             [WEAK]
                ;IMPORT   SystemInit
                IMPORT   __main

                ;LDR      R0, =SystemInit
                ;BLX      R0
                LDR      R0, =__main
                BX       R0
                ENDP

; The default macro is not used for HardFault_Handler
; because this results in a poor debug illusion.
HardFault_Handler PROC
                EXPORT   HardFault_Handler         [WEAK]
                B        .
                ENDP

NMI_Handler     PROC
                EXPORT   NMI_Handler               [WEAK]
                B        .
                ENDP

SVC_Handler     PROC
                EXPORT  SVC_Handler                [WEAK]
                B       .
                ENDP

PendSV_Handler  PROC
                EXPORT   PendSV_Handler           [WEAK]
                B        .
                ENDP

SysTick_Handler PROC
                EXPORT  SysTick_Handler          [WEAK]
                B       .
                ENDP

Default_Handler     PROC 
; 	/* external interrupts handler */ 
                EXPORT  WDT_Handler                 [WEAK]
                EXPORT  Interrupt1_Handler          [WEAK]
                EXPORT  RADIO_DMA_Handler           [WEAK]
                EXPORT  RADIO_TICK_Handler          [WEAK]
                EXPORT  Interrupt4_Handler          [WEAK]
                EXPORT  Interrupt5_Handler          [WEAK]
                EXPORT  Interrupt6_Handler          [WEAK]
                EXPORT  ADC_Handler                 [WEAK]
                EXPORT  UART0_Handler               [WEAK]
                EXPORT  UART1_Handler               [WEAK]
                EXPORT  SPIM0_Handler               [WEAK]
                EXPORT  SPIM1_Handler               [WEAK]
                EXPORT  I2C0_Handler                [WEAK]
                EXPORT  Interrupt13_Handler         [WEAK]
                EXPORT  SPIS0_Handler               [WEAK]
                EXPORT  USB_Handler                 [WEAK]
                EXPORT  GPIO_Handler                [WEAK]
                EXPORT  QDEC_Handler                [WEAK]
                EXPORT  AES_Handler                 [WEAK]
                EXPORT  CAPTURE_Handler             [WEAK]
                EXPORT  CLKCAL_Handler              [WEAK]
                EXPORT  RTC_Handler                 [WEAK]
                EXPORT  SDMA_Handler                [WEAK]
                EXPORT  Interrupt23_Handler         [WEAK]
                EXPORT  TIMER0_Handler              [WEAK]
                EXPORT  TIMER1_Handler              [WEAK]
                EXPORT  TIMER2_Handler              [WEAK]
                EXPORT  TIMER3_Handler              [WEAK]
                EXPORT  TIMER4_Handler              [WEAK]
                EXPORT  TIMER5_Handler              [WEAK]
                EXPORT  TIMER6_Handler              [WEAK]
                EXPORT  TIMER7_Handler              [WEAK]
;	/* external interrupts handler */
WDT_Handler
Interrupt1_Handler
RADIO_DMA_Handler
RADIO_TICK_Handler
Interrupt4_Handler 
Interrupt5_Handler
Interrupt6_Handler
ADC_Handler
UART0_Handler
UART1_Handler
SPIM0_Handler
SPIM1_Handler
I2C0_Handler
Interrupt13_Handler
SPIS0_Handler
USB_Handler
GPIO_Handler
QDEC_Handler
AES_Handler
CAPTURE_Handler
CLKCAL_Handler
RTC_Handler
SDMA_Handler
Interrupt23_Handler
TIMER0_Handler
TIMER1_Handler
TIMER2_Handler
TIMER3_Handler
TIMER4_Handler
TIMER5_Handler
TIMER6_Handler
TIMER7_Handler

                B       .
                ENDP

                ALIGN


; User setup Stack & Heap

                IF       :LNOT::DEF:__MICROLIB
                IMPORT   __use_two_region_memory
                ENDIF

                EXPORT   __stack_limit
                EXPORT   __initial_sp
                IF       Heap_Size != 0                      ; Heap is provided
                EXPORT   __heap_base
                EXPORT   __heap_limit
                ENDIF

                END
