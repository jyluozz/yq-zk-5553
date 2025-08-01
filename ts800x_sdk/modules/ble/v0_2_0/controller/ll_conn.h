#ifndef _LL_CONN_H_
#define _LL_CONN_H_

#include "ll.h"
#include "utils\simple_buf.h"
#include "ts800x_bt_timer.h"
#include <common/bt_buf.h>

struct ll_conn_set
{
    struct
    {
        uint8_t active;
        uint8_t connected;
        uint8_t master;
        uint8_t link_made;
        uint8_t rx_window;
        uint8_t update_chmap;
        uint8_t update_conn;
        uint8_t update_phy;
        uint8_t terminate;
        uint8_t rcv_terminate;
        uint8_t wait_process;
        uint8_t last_rx_data;
        uint8_t in_latency;
        uint8_t enc;
        uint8_t start_enc;
        uint8_t pause_enc;
        uint8_t refresh_enc;
        uint8_t anchor;
        uint8_t wait_ack;
        uint8_t last_rx_ok;
    } status;
    //20 bytes

    // conn_ind packet, total 34 bytes
    uint32_t access;
    uint8_t crcinit[3];
    uint8_t win_size;
    uint16_t win_offset;
    uint16_t interval;
    uint16_t latency;
    uint16_t timeout;
    uint8_t map[5];
    uint8_t hopinc: 5;
    uint8_t sca: 3;

    bt_addr_le_t own_addr;
    bt_addr_le_t peer_addr;
    //48 bytes

    uint8_t handle;
    // connection information
    uint8_t used_ch;
    uint8_t hop;
    uint8_t ch;
    uint32_t anchor;
    uint32_t sync_ts;
    //12 bytes

    uint32_t window_widening;
    uint8_t  state;
    union
    {
        uint8_t pdu[0];
        struct
        {
            uint8_t win_size;
            uint16_t win_offset;
            uint16_t interval;
            uint16_t latency;
            uint16_t timeout;
        } __packed conn_update_ind;
        struct
        {
            uint8_t  chm[5];
        } chan_map_ind;
    } uparam;
    //14 bytes, will be added 10 bytes after

    union
    {
        uint8_t val[0];
        struct
        {
            uint8_t ivm[4];
            uint8_t ivs[4];
        };
    } iv;
    union
    {
        uint8_t val[0];
        struct
        {
            uint8_t skdm[8];
            uint8_t skds[8];
        };
    } skd;
    //24 bytes

    uint8_t rand[8];
    uint8_t ediv[2];
    //10 bytes, add 14 bytes previosly, = 24 bytes

    uint8_t key[16];           // should be 32bit aligned
    uint8_t ltk[16];

    struct
    {
        uint8_t tx_phy; // 0: 1M, 1: 2M, 2: Coded S2, 3: Coded S8
        uint8_t rx_phy; // 0: 1M, 1: 2M, 2: Coded S2, 3: Coded S8
    } mode;

    uint16_t evcnt;
    uint16_t instant;

    union
    {
        uint32_t rctrcnt;
        uint8_t rctr[5];
    };

    union
    {
        uint32_t tctrcnt;
        uint8_t tctr[5];
    };

    BT_TIMER_HandleType sch_timer_handler;

    // hci acl data process
    sys_slist_t tx_acl_queue;
    simple_buf_t *tx_acl_buf;
    uint16_t tx_acl_len;

    // pkt send process
    sys_slist_t tx_queue;
    volatile struct node_tx_pdu *node_tx;

    struct pdu_data_header header;

#if defined(CONFIG_BT_CTRL_LE_PING)
    uint16_t apto_reload;
#endif // CONFIG_BT_CTRL_LE_PING

    int8_t rssi_latest;

    // connection spec.
    uint16_t connMaxTxOctets;
    uint16_t connMaxRxOctets;
    uint16_t connRemoteMaxTxOctets;
    uint16_t connRemoteMaxRxOctets;
    uint16_t connMaxTxTime;
    uint16_t connMaxRxTime;
    uint16_t connRemoteMaxTxTime;
    uint16_t connRemoteMaxRxTime;

    uint16_t connEffectiveMaxTxOctets;
    uint16_t connEffectiveMaxRxOctets;
    uint16_t connEffectiveMaxTxTime;
    uint16_t connEffectiveMaxRxTime;

    struct
    {
        uint32_t features_conn;
        uint32_t features_peer;
    } llcp_feature;
    struct
    {
        uint8_t req;
        uint8_t  version_number;
        uint16_t company_id;
        uint16_t sub_version_number;
    } llcp_version;
    struct
    {
        uint8_t reason_own;
        uint8_t reason_peer;
    } llcp_terminate;
    struct
    {
        uint8_t phy_c_to_p; // bit0: 1M, bit1: 2M, bit2: Coded
        uint8_t phy_p_to_c;
    } llcp_phyupd;

    struct
    {
        uint8_t req;
        uint8_t flags; // 0: prefer s2, prefer s8
        uint8_t tx_phys; // bit0: 1M, bit1: 2M, bit2: Coded
        uint8_t rx_phys;
    } hci_phy_req;
};

void ll_conn_tx_enqueue(struct ll_conn_set *conn, struct node_tx_pdu *node_tx);
struct ll_conn_set *ll_conn_set_get(uint8_t handle);

#endif /* _LL_CONN_H_ */