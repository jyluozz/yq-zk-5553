#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "base/bt_errno.h"
#include <stddef.h>
#include <string.h>

#include "ts800x_flash.h"
#include "bt_storage_kv.h"
#include "keys.h"

#include "base/bt_common.h"

#define LOG_MODULE_NAME bt_storage_kv
#include "bt_log.h"


static const struct bt_storage_kv_impl *kv_obj;

void bt_storage_kv_init_list(struct bt_storage_kv_header *list, uint16_t list_cnt)
{
    (*kv_obj->init_list)(list, list_cnt);
}

int bt_storage_kv_get(uint16_t key, uint8_t *data, int *len)
{
    return (*kv_obj->get)(key, data, len);
}

void bt_storage_kv_set(uint16_t key, uint8_t *data, int len)
{
    (*kv_obj->set)(key, data, len);
}

void bt_storage_kv_delete(uint16_t key, uint8_t *data, int len)
{
    (*kv_obj->delete)(key, data, len);
}

void bt_storage_kv_register(const struct bt_storage_kv_impl *impl)
{
    kv_obj = impl;
}

/*
TS_FLASH_SMP_STR_BASE_ADDR:
KEY_INDEX_LE_KEY_INFO_LIST: < 256  1 page
KEY_INDEX_LE_CCC_ITEM:  < 256  1 page
KEY_INDEX_LE_KEY_INFO_ITEM(__x) : < 1280 5 pages
*/
#define KEY_INDEX_LE_KEY_INFO_LIST_BASE_ADDR    TS_FLASH_SMP_STR_BASE_ADDR      // 0x1003E000
#define KEY_INDEX_LE_KEY_CCC_ITEM_BASE_ADDR     (KEY_INDEX_LE_KEY_INFO_LIST_BASE_ADDR + TS_FLASH_PS)    // 0x1003E200 = 0x1003E000 + 512
#define KEY_INDEX_LE_KEY_INFO_ITEM_BASE_ADDR    (KEY_INDEX_LE_KEY_CCC_ITEM_BASE_ADDR + TS_FLASH_PS)     // 0x1003E400 = 0x1003E200 + 512

#ifdef FLASH_MULTI_AREAS_OVERWRITE
#define KEY_INDEX_MAX_SZ                        (7 * 256)
#define MAX_MULTI_KV_SET_NR                     (2)// CONFIG_BT_MAX_PAIRED//(2)
static TS800X_FLASH_OVWRT_TAG_ts multi_kv_set_info[MAX_MULTI_KV_SET_NR];
static uint8_t multi_kv_set_nr;
#endif

static uint32_t bt_storage_kv_get_flash_addr(uint16_t key)
{
    uint32_t addr;

    if (key & KEY_INDEX_LE_KEY_INFO_LIST)
    {
        addr = KEY_INDEX_LE_KEY_INFO_LIST_BASE_ADDR;
    }
    else if (key & KEY_INDEX_LE_CCC_ITEM)
    {
        addr = KEY_INDEX_LE_KEY_CCC_ITEM_BASE_ADDR;
    }
    else
    {
        uint8_t  idx = key - KEY_INDEX_LE_KEY_INFO_ITEM_BASE;
        uint16_t al_len = (BT_KEYS_STORAGE_LEN + 3) & (~3);

        addr = KEY_INDEX_LE_KEY_INFO_ITEM_BASE_ADDR + (idx * al_len);
    }

    return addr;
}

#ifdef FLASH_MULTI_AREAS_OVERWRITE
//support multi(2 area, in the same 4K sector, and in different 256 bytes) overwrite
void bt_storage_kv_set_multi(uint16_t key, uint8_t *data, int len)
{
    multi_kv_set_info[multi_kv_set_nr].addr = bt_storage_kv_get_flash_addr(key);
    multi_kv_set_info[multi_kv_set_nr].data = data;
    multi_kv_set_info[multi_kv_set_nr].len  = len;

    multi_kv_set_nr++;

    if (multi_kv_set_nr >= MAX_MULTI_KV_SET_NR)
    {
        ts800x_Flash_OverWrite(multi_kv_set_info, multi_kv_set_nr, KEY_INDEX_MAX_SZ);
        multi_kv_set_nr = 0;
    }
}
#endif

static int bt_storage_kv_flash_get(uint16_t key, uint8_t *data, int *len)
{
    uint32_t rd_addr = bt_storage_kv_get_flash_addr(key);

    ts800x_Flash_Read(rd_addr, data, *len);

    return *len;
}

static void bt_storage_kv_flash_set(uint16_t key, uint8_t *data, int len)
{
    #ifdef FLASH_MULTI_AREAS_OVERWRITE
    uint32_t wt_addr = bt_storage_kv_get_flash_addr(key);

    ts800x_Flash_OverWrite_Single(wt_addr, data, len, KEY_INDEX_MAX_SZ);
    #else
    do
    {
        if (key & (KEY_INDEX_LE_KEY_INFO_LIST | KEY_INDEX_LE_CCC_ITEM))
        {
            uint32_t wt_addr = KEY_INDEX_LE_KEY_INFO_LIST_BASE_ADDR;
            if (key & KEY_INDEX_LE_CCC_ITEM) wt_addr = KEY_INDEX_LE_KEY_CCC_ITEM_BASE_ADDR;
            TS800X_FLASH_PAGE_ERASE(wt_addr);
            ts800x_Flash_Write(wt_addr, data, len);
            break;
        }

        uint8_t  idx = key - KEY_INDEX_LE_KEY_INFO_ITEM_BASE;
        uint16_t al_len = (BT_KEYS_STORAGE_LEN + 3) & (~3);
        uint32_t acc_addr = KEY_INDEX_LE_KEY_INFO_ITEM_BASE_ADDR + (idx * al_len);

        ts800x_Flash_OverWrite(acc_addr, data, len);
    } while (0);
    #endif
}

static const struct bt_storage_kv_impl  bt_storage_kv_impl_flash =
{
    .get = bt_storage_kv_flash_get,
    .set = bt_storage_kv_flash_set,
    .delete = NULL,
    .init_list = NULL
};

void bt_keys_loading(void);
void bt_storage_kv_flash_init()
{
    ts800x_Flash_Sector_Erase(TS_FLASH_OVWT_CACHE_ADDR, 1);

    bt_storage_kv_register(&bt_storage_kv_impl_flash);

    bt_keys_loading();
}

