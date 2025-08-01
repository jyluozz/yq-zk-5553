#ifndef __TS800X_FLASH_H__
#define __TS800X_FLASH_H__
#include <stdint.h>

// #include "ts800x_config.h"
#include "ts800x.h"

#define FLASH_MULTI_AREAS_OVERWRITE

#ifndef TS_FLASH_PS_512
#define TS_FLASH_PS_512
#endif

#ifndef TS_FLASE_BASE_ADDR
#define TS_FLASE_BASE_ADDR  0x10000000
#endif

#ifndef TS_FLASE_TOTAL_SIZE
#define TS_FLASE_TOTAL_SIZE (256 * 1024)
#endif

#ifndef TS_FLASH_TAIL_RS
#define TS_FLASH_TAIL_RS    (8 * 1024)
#endif

#ifndef TS_FLASH_HAS_PE
#define TS_FLASH_HAS_PE
#endif

#ifndef TS_FLASH_SS_BITS
#define TS_FLASH_SS_BITS    12
#endif

#ifndef TS_FLASH_SS
#define TS_FLASH_SS         (1 << TS_FLASH_SS_BITS) // 4KB
#endif

#ifdef TS_FLASH_HAS_PE
    #ifndef TS_FLASH_PS_BITS
        #ifdef TS_FLASH_PS_512
        #define TS_FLASH_PS_BITS    9 // 9:page size is 512KB
        #else
        #define TS_FLASH_PS_BITS    8 // 8:page size is 256KB
        #endif
    #endif

    #ifndef TS_FLASH_PS
    #define TS_FLASH_PS         (1 << TS_FLASH_PS_BITS)
    #endif
#else
    #ifndef TS_FLASH_PS
    #define TS_FLASH_PS  TS_FLASH_SS
    #endif
#endif

#ifndef TS_FLASH_SMP_STR_BASE_ADDR
#define TS_FLASH_SMP_STR_BASE_ADDR  (TS_FLASE_BASE_ADDR + TS_FLASE_TOTAL_SIZE - TS_FLASH_TAIL_RS)  // 0x1003E000
#endif
// NOTE END

#define TS_FLASH_SECTOR_SIZE TS_FLASH_SS    // 4KB

#ifdef TS_FLASH_HAS_PE
#define TS_FLASH_PAGE_SIZE  TS_FLASH_PS     // 512Bytes
#else
#define TS_FLASH_PAGE_SIZE  TS_FLASH_SECTOR_SIZE
#endif

#define TS_FLASH_OVWT_CACHE_ADDR    (TS_FLASE_BASE_ADDR + TS_FLASE_TOTAL_SIZE - TS_FLASH_TAIL_RS - TS_FLASH_SECTOR_SIZE) // 0x1003D000

//when multi areas overwirte, all areas must in the same 4k bytes sector, and in diffrent 256 bytes area
typedef struct
{
    uint32_t addr;
    void *   data;
    uint16_t len;
} TS800X_FLASH_OVWRT_TAG_ts;

static inline void ts800x_Flash_Lock()
{
	__disable_irq();
}

static inline void ts800x_Flash_UnLock()
{
	__enable_irq();
}

#ifdef FLASH_MULTI_AREAS_OVERWRITE
/* @note: the flash over write api only be used to hid save smp key info */
void ts800x_Flash_OverWrite(TS800X_FLASH_OVWRT_TAG_ts * ovwrt_info, uint32_t ovwrt_info_sz, uint32_t sec_valid_max_offset);

static inline void ts800x_Flash_OverWrite_Single(uint32_t addr, uint8_t * buf, uint32_t len, uint32_t sec_valid_max_offset)
{
    TS800X_FLASH_OVWRT_TAG_ts ovwrt_i = {addr, buf, len};

    ts800x_Flash_OverWrite(&ovwrt_i, 1, sec_valid_max_offset);
}
#else
void ts800x_Flash_OverWrite(uint32_t addr, uint8_t *buf, uint32_t len);
#endif
void ts800x_Flash_Sector_Erase(uint32_t dst, uint16_t sec_nr);
void ts800x_Flash_Read(uint32_t addr, uint8_t *buf, uint32_t len);
void ts800x_Flash_Write(uint32_t addr, uint8_t *buf, uint32_t len);
void ts800x_Flash_Get_UID(uint32_t *data);
void ts800x_Flash_Get_Device_Addr(uint8_t *dev_addr);
#ifdef TS_FLASH_HAS_PE
void ts800x_Flash_Erase_Base(char *dst, int length
                            #ifdef TS_FLASH_HAS_PE
                            , uint8_t pe_flag
                            #endif
                            );
void ts800x_Flash_Page_Erase_Single(uint32_t addr);
void ts800x_Flash_Sector_Erase_Single(uint32_t addr);
#define TS800X_FLASH_PAGE_ERASE(ADDR)  ts800x_Flash_Page_Erase_Single(ADDR)
#else
#define TS800X_FLASH_PAGE_ERASE(ADDR)
#endif

#endif
