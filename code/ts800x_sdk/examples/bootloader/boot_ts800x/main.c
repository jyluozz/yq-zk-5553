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

#include "ts800x_flash.h"
#include "tinycrypt/sha256.h"

#define TS_FLASE_BASE_ADDR          0x10000000
#define TS_FLASE_TOTAL_SIZE         (256 * 1024)
#define TS_FLASH_TAIL_RS            (8 * 1024)

#define TS_FOTAS_INFO_OFFSET_SIZE   (4 * 1024)
#define TS_FOTAS_PAGE_SIZE          (256)
#define TS_FOTAS_SECTOR_SIZE        (4096)

#define TS_FOTA_CFG_FLASH_BASE_ADDR (TS_FLASE_BASE_ADDR + TS_FLASE_TOTAL_SIZE - TS_FLASH_TAIL_RS + TS_FOTAS_INFO_OFFSET_SIZE)
#define TS_FOTA_CHECK_FLAG          0x12345678

typedef void (*APP_FUNC)();

struct ts_fota_digest
{
    uint8_t data[32];
};

struct ts_fota_copy_info
{
    uint32_t fw_copy_src_addr;
    uint32_t fw_copy_dst_addr;
    uint32_t fw_copy_size;
};

struct ts_fota_cfg_info
{
    uint32_t  pending_ota;
    uint32_t  erase_flag;
    uint32_t  boot_addr;
    struct ts_fota_copy_info  cpy_info;
};

void ts_fota_cpy_process(struct ts_fota_cfg_info * ota_cfg_info_ptr)
{
    uint32_t cp_sz  = ota_cfg_info_ptr->cpy_info.fw_copy_size;
    uint32_t cp_src = ota_cfg_info_ptr->cpy_info.fw_copy_src_addr;
    uint32_t cp_dst = ota_cfg_info_ptr->cpy_info.fw_copy_dst_addr;
    uint32_t sec_nb = (cp_sz + TS_FOTAS_SECTOR_SIZE - 1) / TS_FOTAS_SECTOR_SIZE;

    ts800x_Flash_Sector_Erase(cp_dst, sec_nb);  // multi sectors erase
    FEED_WTD(TS_FEED_WDG_TIME);
    ts800x_Flash_Write(cp_dst, (uint8_t *)cp_src, cp_sz);
    if(0==memcmp((uint8_t *)cp_src, (uint8_t *)cp_dst, cp_sz))
    {
        ota_cfg_info_ptr->pending_ota = 0xFFFFFFFF;
        ota_cfg_info_ptr->cpy_info.fw_copy_size = 0;
        TS800X_FLASH_PAGE_ERASE(TS_FOTA_CFG_FLASH_BASE_ADDR);
    }
    REG_WRT(0x40000008, 1);  // reset system
    __WFI();
}

void ts_fota_reboot_chk()
{
    struct ts_fota_cfg_info  ota_cfg_info;
    ts800x_Flash_Read(TS_FOTA_CFG_FLASH_BASE_ADDR, (uint8_t *)&ota_cfg_info, sizeof(struct ts_fota_cfg_info));

    if (ota_cfg_info.pending_ota == TS_FOTA_CHECK_FLAG)
    {
        if (ota_cfg_info.cpy_info.fw_copy_size)
        {
            FEED_WTD(TS_FEED_WDG_TIME);
            ts_fota_cpy_process(&ota_cfg_info);
            while(1);
            //will reset
        }
    }
}

static void boot_app(uint32_t base)
{
    APP_FUNC jump2app;

    __disable_irq();
    __set_PSP(*(uint32_t *)(base));
    __set_MSP(*(uint32_t *)base);
    jump2app = (APP_FUNC)(*(uint32_t *)0x10002004);
    jump2app();
}

int main(void)
{
    void SystemInit (void);
    SystemInit();
    ts_fota_reboot_chk();
    boot_app(0x10002000);

    while(1)
    {

    }
}

