#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "host/keys.h"


#include "host/conn.h"
#include <hci/hci_def.h>

#define LOG_MODULE_NAME bt_keys
#include "bt_log.h"

#include "gatt.h"
#include "hci_core.h"
#include "host/smp.h"
#include "crypto.h"

#include "ts800x_flash.h"
#include "utils/bt_storage_kv.h"

#if defined(CONFIG_BT_SMP) && (defined(CONFIG_TEST_ROM) || !defined(CONFIG_ROM_CODE_MODE))

#define BT_SETTINGS_KEY_MAX          (0x10 - 1)//CONFIG_BT_MAX_PAIRED//(0x10 - 1)   //total size  < 256 bytes(one page)
#define BT_KEYS_LIST_INFO_MAGIC_INFO (0xaabb)

struct bt_storage_kv_key_list_item
{
    uint32_t  access_cnts;
    uint8_t   rsved;
    uint8_t   ccc_item_bmp;
    uint16_t  keys;
    uint8_t   id;
    bt_addr_le_t addr;
};

struct bt_storage_kv_key_list_header
{
    uint16_t magic;
    uint8_t  item_nr;
    uint8_t  new_item;
    struct bt_storage_kv_key_list_item items[BT_SETTINGS_KEY_MAX];
    uint32_t cur_cnts;
};

#define MAX_KV_CCC_ITEM  8
struct bt_storage_kv_ccc_item
{
    uint16_t ccc_handle[BT_SETTINGS_KEY_MAX][MAX_KV_CCC_ITEM];
};

#if defined(CONFIG_BT_KEY_STORE)
static struct bt_storage_kv_key_list_header key_list_info;
static struct bt_storage_kv_ccc_item ccc_item_info;
#endif

static struct bt_keys key_pool[CONFIG_BT_MAX_PAIRED];

static void bt_storage_kv_init_key_pool()
{
    for (int i = 0; i < ARRAY_SIZE(key_pool); i++)
    {
        struct bt_keys * keys = &key_pool[i];
        keys->id = 0xFF;
    }
}

void bt_storage_kv_init_key_list_info()
{
    struct bt_storage_kv_key_list_header *list_info = &key_list_info;

    if (list_info->item_nr == 0) return;

    list_info->magic = BT_KEYS_LIST_INFO_MAGIC_INFO;
    list_info->item_nr = 0;
    list_info->cur_cnts = 0;

    for (int i = 0; i < BT_SETTINGS_KEY_MAX; i++)
    {
        list_info->items[i].ccc_item_bmp = 0;
        list_info->items[i].id = 0xFF;
    }

    bt_storage_kv_init_key_pool();
    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                      sizeof(struct bt_storage_kv_key_list_header));
}

void bt_storage_kv_get_key_list_info()
{
    struct bt_storage_kv_key_list_header *list_info = &key_list_info;
    int len = sizeof(struct bt_storage_kv_key_list_header);
    (void)bt_storage_kv_get(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info, &len);
    if (list_info->magic != BT_KEYS_LIST_INFO_MAGIC_INFO)
    {
        bt_storage_kv_init_key_list_info();
    }
}

int bt_storage_kv_get_key_list_info_pos(struct bt_storage_kv_key_list_header *list_info, uint8_t id,
                                        const bt_addr_le_t *addr, uint8_t * u_idx)
{
    int pos = -1, unused_idx = -1, oldest_idx = -1;
    int32_t cur_acc_cnts = -1;

    if (list_info->item_nr > 0)
    {
        for (int i = 0; i < BT_SETTINGS_KEY_MAX; i++)
        {
            struct bt_storage_kv_key_list_item *item = &list_info->items[i];

            if (item->id == 0xFF)
            {//not used
                if (unused_idx == -1) unused_idx = i;  //first unused item

                continue;
            }

            if (u_idx && unused_idx == -1)
            {// append and not found unused item
                int32_t item_cnts = (int)(item->access_cnts);// + item->base_cnts);
                if (cur_acc_cnts < item_cnts)
                {//the older item
                    oldest_idx = i;
                    cur_acc_cnts = item_cnts;
                }
            }

            if (pos == -1 && id == item->id && !bt_addr_le_cmp(&item->addr, addr))
            {//not found and matched id and address
                pos = i;

                //(delete and found) or (append and found unused item), break. otherwise, continue
                if (!u_idx || (u_idx && unused_idx != -1)) break;
            }
        }
    }
    else unused_idx = 0;

    if (u_idx)
    {
        *u_idx = (unused_idx == -1) ? oldest_idx : unused_idx;
    }

    //not found and got one unused pos, add
    if (pos == -1 && unused_idx != -1) list_info->new_item = 1;

    return pos;
}

// int bt_storage_kv_get_key_list_info_index(struct bt_storage_kv_key_list_header *list_info,
//                                           uint8_t id, const bt_addr_le_t *addr, uint8_t * unused_idx)
// {
//     int select_index = -1;
//     int pos = bt_storage_kv_get_key_list_info_pos(list_info, id, addr, unused_idx);
//     if (pos >= 0)
//     {
//         select_index = list_info->items[pos].index;
//     }

//     return select_index;
// }

void bt_storage_kv_set_key_list_info_append(struct bt_storage_kv_key_list_header *list_info,
                                            struct bt_keys *keys, uint8_t index)
{
    uint8_t store_index = index;
    struct bt_storage_kv_key_list_item *item = &list_info->items[store_index];

    item->access_cnts = list_info->cur_cnts;
    list_info->cur_cnts++;
    //item->base_cnts = list_info->item_nr;
    item->keys = keys->keys;
    item->id = keys->id;
    item->ccc_item_bmp = 0;

    list_info->item_nr += list_info->new_item;

    bt_addr_le_copy(&item->addr, &keys->addr);

    #ifdef FLASH_MULTI_AREAS_OVERWRITE
    bt_storage_kv_set_multi(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                        sizeof(struct bt_storage_kv_key_list_header));

    bt_storage_kv_set_multi(KEY_INDEX_LE_KEY_INFO_ITEM(index), keys->storage_start, BT_KEYS_STORAGE_LEN);
    #else
    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                        sizeof(struct bt_storage_kv_key_list_header));
    #endif
}

void bt_storage_kv_set_key_list_info_delete(struct bt_storage_kv_key_list_header *list_info,
                                            uint8_t id, const bt_addr_le_t *addr)
{
    if (list_info->item_nr > 0)
    {
        int pos = bt_storage_kv_get_key_list_info_pos(list_info, id, addr, NULL);
        if (pos >= 0)
        {
            //update base_cnts
            for (int i = 0; i < BT_SETTINGS_KEY_MAX; i++)
            {
              //  struct bt_storage_kv_key_list_item *item = &list_info->items[i];
              //  if (item->id != 0xFF && item->base_cnts >= list_info->item_nr) item->base_cnts--;
            }

            list_info->item_nr--;
            list_info->items[pos].id = 0xFF;

            bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                            sizeof(struct bt_storage_kv_key_list_header));
        }
    }
}

#ifndef FLASH_MULTI_AREAS_OVERWRITE
void bt_storage_kv_set_key_item(uint8_t index, struct bt_keys *keys)
{
    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_ITEM(index), keys->storage_start, BT_KEYS_STORAGE_LEN);
}
#endif

int bt_storage_kv_get_key_item(uint8_t index, struct bt_keys *keys)
{
    int len = BT_KEYS_STORAGE_LEN;
    return bt_storage_kv_get(KEY_INDEX_LE_KEY_INFO_ITEM(index), keys->storage_start, &len);
}

void bt_storage_kv_get_ccc_item_info()
{
    int len = sizeof(ccc_item_info);
    (void)bt_storage_kv_get(KEY_INDEX_LE_CCC_ITEM, (uint8_t *)&ccc_item_info, &len);
    // TODO log key ccc item
}

static uint8_t bt_storage_kv_find_ccc_item(uint16_t h, uint8_t id, const bt_addr_le_t *addr, uint8_t * k_idx, uint8_t * c_idx)
{
    for (int i = 0; i < BT_SETTINGS_KEY_MAX; i++)
    {
        struct bt_storage_kv_key_list_item * ki = &key_list_info.items[i];
        if (ki->id == id && bt_addr_le_eq(&ki->addr, addr))
        {
            if (k_idx) *k_idx = i;

            uint8_t bmp_tmp = ki->ccc_item_bmp;
            for (int j = 0; j < MAX_KV_CCC_ITEM; j++)
            {
                if (!(bmp_tmp & (1 << j)))
                {
                    if (c_idx && (*c_idx == 0xFF)) *c_idx = j;
                }
                else if (ccc_item_info.ccc_handle[i][j] == h) return j;
            }

            break;
        }
    }

    return MAX_KV_CCC_ITEM;
}

uint8_t bt_storage_kv_is_ccc_item_set(uint16_t h, uint8_t id, const bt_addr_le_t *addr)
{
    uint8_t key_idx = 0xFF, unused_ccc_idx = 0xFF;
    uint8_t idx = bt_storage_kv_find_ccc_item(h, id, addr, &key_idx, &unused_ccc_idx) ;

    LOG_DBG("ccc item set: find idx:%d, key idx:%d, unused ccc idx:%d", idx, key_idx, unused_ccc_idx);
    return (idx < MAX_KV_CCC_ITEM);
//    return (bt_storage_kv_find_ccc_item(h, id, addr, NULL, NULL) < MAX_KV_CCC_ITEM);
}

void bt_storage_kv_add_ccc_item(uint16_t h, uint8_t id, const bt_addr_le_t *addr)
{
    uint8_t key_idx = 0xFF, unused_ccc_idx = 0xFF;
    uint8_t idx = bt_storage_kv_find_ccc_item(h, id, addr, &key_idx, &unused_ccc_idx);

    if (idx < MAX_KV_CCC_ITEM) return; //existed
    if (key_idx == 0xFF) return;  //the key not found

    ccc_item_info.ccc_handle[key_idx][unused_ccc_idx] = h;
    key_list_info.items[key_idx].ccc_item_bmp |= (1 << unused_ccc_idx);

    #ifdef FLASH_MULTI_AREAS_OVERWRITE
    bt_storage_kv_set_multi(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)&key_list_info,
                    sizeof(struct bt_storage_kv_key_list_header));
    bt_storage_kv_set_multi(KEY_INDEX_LE_CCC_ITEM, (uint8_t *)&ccc_item_info, sizeof(ccc_item_info));
    #else
    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)&key_list_info,
                    sizeof(struct bt_storage_kv_key_list_header));
    bt_storage_kv_set(KEY_INDEX_LE_CCC_ITEM, (uint8_t *)&ccc_item_info, sizeof(ccc_item_info));
    #endif
}

void bt_storage_kv_del_ccc_item(uint16_t h, uint8_t id, const bt_addr_le_t *addr)
{
    uint8_t key_idx = 0;
    uint8_t idx = bt_storage_kv_find_ccc_item(h, id, addr, &key_idx, NULL);

    if (idx == MAX_KV_CCC_ITEM) return;

    key_list_info.items[key_idx].ccc_item_bmp &= (~(1 << idx));

    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)&key_list_info,
                    sizeof(struct bt_storage_kv_key_list_header));
}

#if defined(CONFIG_BT_KEY_STORE)
static void bt_storage_kv_key_store(struct bt_keys *keys)
{
    uint8_t n_idx;
    int select_index = -1;

    struct bt_storage_kv_key_list_header * list_info = &key_list_info;

    list_info->new_item = 0;
    select_index = bt_storage_kv_get_key_list_info_pos(list_info, keys->id, &keys->addr, &n_idx);

    if (select_index < 0)
    {
        select_index = n_idx;
    }

    bt_storage_kv_set_key_list_info_append(list_info, keys, select_index);
    #ifndef FLASH_MULTI_AREAS_OVERWRITE
    bt_storage_kv_set_key_item(select_index, keys);
    #endif
}
#endif

// static int bt_storage_kv_key_get(struct bt_keys *keys)
// {
//     uint8_t id = keys->id;
//     bt_addr_le_t *addr = &keys->addr;
//     struct bt_storage_kv_key_list_header * list_info = &key_list_info;

//     int select_index = bt_storage_kv_get_key_list_info_pos(list_info, id, addr, (uint8_t *)0xFEFEFEFE);

//     if (select_index < 0)
//     {
//         return -1;
//     }

//     bt_storage_kv_get_key_item(select_index, keys);

//     return 0;
// }

#if defined(CONFIG_BT_KEY_STORE)
static void bt_storage_kv_key_delete(struct bt_keys *keys)
{
    uint8_t id = keys->id;
    bt_addr_le_t *addr = &keys->addr;
    struct bt_storage_kv_key_list_header * list_info = &key_list_info;

    bt_storage_kv_set_key_list_info_delete(list_info, id, addr);
}
#endif

int kga_f_u_idx;
struct bt_keys * bt_keys_get_addr(uint8_t id, const bt_addr_le_t *addr)
{
    struct bt_keys * rlt_keys;
    int f_u_idx;

    kga_f_u_idx = -1;
    rlt_keys = bt_keys_find(0xFF, id, addr);

    if (rlt_keys) return rlt_keys;

    f_u_idx = kga_f_u_idx;

    // uint8_t * ptest = (uint8_t *)addr->a.val;
    // printf("ga: %02X%02X%02X%02X%02X%02X\n", ptest[0], ptest[1], ptest[2], ptest[3], ptest[4], ptest[5]);

    // for (int i = 0; i < ARRAY_SIZE(key_pool); i++)
    // {
    //     struct bt_keys * keys = &key_pool[i];

    //     if (keys->id != 0xFF)
    //     {
    //         if (keys->id == id && bt_addr_le_eq(&keys->addr, addr))
    //         {
    //             return keys;
    //         }
    //     }
    //     else
    //     {
    //         f_u_idx = i;
    //     }
    // }

    if (f_u_idx != -1)
    {
        memset(&key_pool[f_u_idx], 0, sizeof(struct bt_keys));
        bt_addr_le_copy(&key_pool[f_u_idx].addr, addr);
        key_pool[f_u_idx].id = id;

        return &key_pool[f_u_idx];
    }

    return NULL;
}

// void bt_foreach_bond(uint8_t id, void (*func)(const struct bt_bond_info *info, void *user_data),
//                      void *user_data)
// {
//     int i;

//     BT_ASSERT(func != NULL);

//     for (i = 0; i < ARRAY_SIZE(key_pool); i++)
//     {
//         struct bt_keys *keys = &key_pool[i];

//         if (keys->keys && keys->id == id)
//         {
//             struct bt_bond_info info;

//             bt_addr_le_copy(&info.addr, &keys->addr);
//             func(&info, user_data);
//         }
//     }
// }

// void bt_keys_foreach_type(enum bt_keys_type type, void (*func)(struct bt_keys *keys, void *data),
//                           void *data)
// {
//     int i;

//     BT_ASSERT(func != NULL);

//     for (i = 0; i < ARRAY_SIZE(key_pool); i++)
//     {
//         if ((key_pool[i].keys & type))
//         {
//             func(&key_pool[i], data);
//         }
//     }
// }

struct bt_keys * bt_keys_find(enum bt_keys_type type, uint8_t id, const bt_addr_le_t *addr)
{
    int f_u_idx = -1;

    // uint8_t * ptest = (uint8_t *)addr->a.val;
    // printf("kf: %02X%02X%02X%02X%02X%02X\n", ptest[0], ptest[1], ptest[2], ptest[3], ptest[4], ptest[5]);

    for (int i = 0; i < ARRAY_SIZE(key_pool); i++)
    {
        if (key_pool[i].id != 0xFF)
        {
            if ((type == 0xFF || (key_pool[i].keys & type)) && key_pool[i].id == id &&
                bt_addr_le_eq(&key_pool[i].addr, addr))
            {
                return &key_pool[i];
            }
        }
        else
        {
            f_u_idx = i;
        }
    }

    if (f_u_idx != -1)
    {
        struct bt_storage_kv_key_list_header * list_info = &key_list_info;

        for (int i = 0; i < BT_SETTINGS_KEY_MAX; i++)
        {
            struct bt_storage_kv_key_list_item * item = &list_info->items[i];

            if (item->id == id && (type == 0xFF || (item->keys & type)) &&
                bt_addr_le_eq(&item->addr, addr))
            {
                bt_storage_kv_get_key_item(i, &key_pool[f_u_idx]);

                list_info->items[i].access_cnts = list_info->cur_cnts;
                list_info->cur_cnts++;

                #ifdef TS_KEY_AGING_CTRL
                bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                                sizeof(struct bt_storage_kv_key_list_header));
                #else
                #ifndef FLASH_MULTI_AREAS_OVERWRITE
                bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                                sizeof(struct bt_storage_kv_key_list_header));
                #endif
                #endif

                key_pool[f_u_idx].id = id;
                key_pool[f_u_idx].addr = list_info->items[i].addr;

                return &key_pool[f_u_idx];
            }
        }

        kga_f_u_idx = f_u_idx;
    }

    return NULL;
}

struct bt_keys * bt_keys_get_type(enum bt_keys_type type, uint8_t id, const bt_addr_le_t *addr)
{
    struct bt_keys *keys;

    keys = bt_keys_find(type, id, addr);
    if (keys)
    {
        return keys;
    }

    keys = bt_keys_get_addr(id, addr);
    if (!keys)
    {
        return NULL;
    }

    bt_keys_add_type(keys, type);

    return keys;
}

static void ah(const uint8_t irk[16], const uint8_t r[3], uint8_t out[3])
{
	uint8_t res[16];

	/* r' = padding || r */
	memcpy(res, r, 3);
	(void)memset(res + 3, 0, 13);

	(void)bt_encrypt_le(irk, res, res);

	/* The output of the random address function ah is:
	 *      ah(h, r) = e(k, r') mod 2^24
	 * The output of the security function e is then truncated to 24 bits
	 * by taking the least significant 24 bits of the output of e as the
	 * result of ah.
	 */
	memcpy(out, res, 3);
}

static uint8_t bt_rpa_irk_matches(const uint8_t irk[16], const bt_addr_t *addr)
{
	uint8_t hash[3];

	ah(irk, addr->val + 3, hash);

	return !memcmp(addr->val, hash, 3);
}

struct bt_keys * bt_keys_find_irk(uint8_t id, const bt_addr_le_t *addr)
{
    int i, f_u_idx = -1;

    if (!bt_addr_le_is_rpa(addr)) return NULL;

    for (i = 0; i < ARRAY_SIZE(key_pool); i++)
    {
        if (key_pool[i].id == 0xFF)
        {
            if (f_u_idx == -1) f_u_idx = i;
            continue;
        }

        if (!(key_pool[i].keys & BT_KEYS_IRK)) continue;
        if (key_pool[i].id == id)
        {
            if (!bt_addr_cmp(&addr->a, &key_pool[i].irk.rpa)) return &key_pool[i];
            if (bt_rpa_irk_matches(key_pool[i].irk.val, &addr->a))
            {
                f_u_idx = i;
                break;
            }
        }
    }

    if (f_u_idx != -1)
    {
        struct bt_storage_kv_key_list_header * list_info = &key_list_info;

        for (i = 0; i < BT_SETTINGS_KEY_MAX; i++)
        {
            struct bt_storage_kv_key_list_item * item = &list_info->items[i];

            if (item->id == id && (item->keys & BT_KEYS_IRK))
            {
                uint8_t found = 0, up_flag = 0;

                bt_storage_kv_get_key_item(i, &key_pool[f_u_idx]);

                if (!bt_addr_cmp(&key_pool[f_u_idx].irk.rpa, &addr->a)) found = 1;
                else if (bt_rpa_irk_matches(key_pool[f_u_idx].irk.val, &addr->a))
                {
                    bt_addr_copy(&key_pool[f_u_idx].irk.rpa, &addr->a);
                    found = 1;
                    up_flag = 1;
                }

                if (found)
                {
                    list_info->items[i].access_cnts = list_info->cur_cnts;
                    list_info->cur_cnts++;

                    #ifdef FLASH_MULTI_AREAS_OVERWRITE
                    #ifdef TS_KEY_AGING_CTRL
                    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                                    sizeof(struct bt_storage_kv_key_list_header));
                    #endif

                    if (up_flag) bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_ITEM(i), key_pool[f_u_idx].storage_start, BT_KEYS_STORAGE_LEN);
                        // bt_storage_kv_set_key_item(i, &key_pool[f_u_idx]);
                    #else
                    bt_storage_kv_set(KEY_INDEX_LE_KEY_INFO_LIST, (uint8_t *)list_info,
                                    sizeof(struct bt_storage_kv_key_list_header));
                    if (up_flag) bt_storage_kv_set_key_item(i, &key_pool[f_u_idx]);
                    #endif

                    key_pool[f_u_idx].id = id;
                    key_pool[f_u_idx].addr = list_info->items[i].addr;

                    return &key_pool[f_u_idx];
                }
            }
        }

        key_pool[f_u_idx].id = 0xFF;
    }

    return NULL;
}

static struct bt_keys keys_for_find_addr;
struct bt_keys *bt_keys_find_addr(uint8_t id, const bt_addr_le_t *addr)
{
    struct bt_storage_kv_key_list_header * list_info = &key_list_info;

    for (int i = 0; i < BT_SETTINGS_KEY_MAX; i++)
    {
        struct bt_storage_kv_key_list_item * item = &list_info->items[i];

        if (item->id == id && bt_addr_le_eq(&item->addr, addr))
        {
            bt_storage_kv_get_key_item(i, &keys_for_find_addr);

            keys_for_find_addr.id   = id;
            keys_for_find_addr.addr = *addr;

            return &keys_for_find_addr;
        }
    }

    return NULL;
}

void bt_keys_add_type(struct bt_keys *keys, enum bt_keys_type type)
{
    keys->keys |= type;
}

void bt_keys_clear(struct bt_keys *keys)
{
#if defined(CONFIG_BT_KEY_STORE)
    bt_storage_kv_key_delete(keys);
#endif

    (void)memset(keys, 0, sizeof(*keys));

    keys->id = 0xFF;  //0xFF: unused state
}

#if defined(CONFIG_BT_KEY_STORE)
int bt_keys_store(struct bt_keys *keys)
{
    // uint8_t * ptest = keys->addr.a.val;
    // printf("ks: %02X%02X%02X%02X%02X%02X\n", ptest[0], ptest[1], ptest[2], ptest[3], ptest[4], ptest[5]);

    bt_storage_kv_key_store(keys);

    return 0;
}

void bt_keys_loading(void)
{
    bt_storage_kv_get_key_list_info();
    bt_storage_kv_get_ccc_item_info();
    bt_storage_kv_init_key_pool();
}
#endif /* CONFIG_BT_KEY_STORE */

#endif /* defined(CONFIG_BT_SMP) */
