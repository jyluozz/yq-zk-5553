/*
 * Copyright (c) 2017-2021 Nordic Semiconductor ASA
 * Copyright (c) 2015-2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _ZEPHYR_POLLING_HOST_INITIAL_SCAN_H_
#define _ZEPHYR_POLLING_HOST_INITIAL_SCAN_H_

#include "base/bt_common.h"
#include "common/gap_def.h"
#include "hci/hci_def.h"


int hci_send_cmd_le_create_conn(uint16_t scan_interval, uint16_t scan_window, uint8_t filter_policy,
    const bt_addr_le_t* peer_addr, uint8_t own_addr_type,
    uint16_t conn_interval_min, uint16_t conn_interval_max, uint16_t conn_latency, uint16_t supervision_timeout,
    uint16_t min_ce_len, uint16_t max_ce_len);
int hci_send_cmd_le_create_conn_cancel(void);

#endif /* _ZEPHYR_POLLING_HOST_INITIAL_SCAN_H_ */