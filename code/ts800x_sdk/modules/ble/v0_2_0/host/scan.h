/*
 * Copyright (c) 2017-2021 Nordic Semiconductor ASA
 * Copyright (c) 2015-2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _ZEPHYR_POLLING_HOST_SCAN_H_
#define _ZEPHYR_POLLING_HOST_SCAN_H_

#include "base/bt_common.h"
#include "common/gap_def.h"
#include "hci/hci_def.h"

#include "common/bt_buf.h"

/**
 * @typedef bt_le_scan_cb_t
 * @brief Callback type for reporting LE scan results.
 *
 * A function of this type is given to the bt_le_scan_start() function
 * and will be called for any discovered LE device.
 *
 * @param addr Advertiser LE address and type.
 * @param rssi Strength of advertiser signal.
 * @param adv_type Type of advertising response from advertiser.
 *                 Uses the BT_GAP_ADV_TYPE_* values.
 * @param buf Buffer containing advertiser data.
 */
typedef void bt_le_scan_cb_t(const bt_addr_le_t *addr, int8_t rssi, uint8_t adv_type,
                             simple_buf_base_t *buf);

/** LE advertisement and scan response packet information */
struct bt_le_scan_recv_info
{
    /**
     * @brief Advertiser LE address and type.
     *
     * If advertiser is anonymous then this address will be
     * @ref BT_ADDR_LE_ANY.
     */
    const bt_addr_le_t *addr;

    /** Advertising Set Identifier. */
    uint8_t sid;

    /** Strength of advertiser signal. */
    int8_t rssi;

    /** Transmit power of the advertiser. */
    int8_t tx_power;

    /**
     * @brief Advertising packet type.
     *
     * Uses the BT_GAP_ADV_TYPE_* value.
     *
     * May indicate that this is a scan response if the type is
     * @ref BT_GAP_ADV_TYPE_SCAN_RSP.
     */
    uint8_t adv_type;

    /**
     * @brief Advertising packet properties bitfield.
     *
     * Uses the BT_GAP_ADV_PROP_* values.
     * May indicate that this is a scan response if the value contains the
     * @ref BT_GAP_ADV_PROP_SCAN_RESPONSE bit.
     *
     */
    uint16_t adv_props;

    /**
     * @brief Periodic advertising interval.
     *
     * If 0 there is no periodic advertising.
     */
    uint16_t interval;

    /** Primary advertising channel PHY. */
    uint8_t primary_phy;

    /** Secondary advertising channel PHY. */
    uint8_t secondary_phy;
};

void bt_hci_le_adv_report(simple_buf_t *buf);

int hci_send_cmd_le_set_scan_param(uint8_t scan_type, uint16_t interval, uint16_t window,
    uint8_t addr_type, uint8_t filter_policy);
int hci_send_cmd_le_set_scan_enable(uint8_t enable, uint8_t filter_dup);

void bt_scan_register_cb(bt_le_scan_cb_t cb);
void bt_scan_reset(void);
#endif /* _ZEPHYR_POLLING_HOST_SCAN_H_ */