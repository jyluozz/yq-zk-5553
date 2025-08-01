#include "ts800x_config.h"

#include "pdu.h"
#include "system.h"
#include "ll_conn.h"

struct ll_adv_set
{
    uint8_t is_enabled;
    uint8_t adv_type;
    uint8_t state;
    uint8_t chan_map;

    uint8_t chan_map_curr;
    uint8_t filter_policy;
    uint16_t interval; //unit 0.625 msec

    BT_TIMER_HandleType sch_timer_handler;

    struct pdu_adv adv_data;
    struct pdu_adv scan_rsp;
};

extern struct ll_adv_set ll_adv;
uint8_t ll_adv_data_get(uint8_t * data)
{
    struct ll_adv_set *adv = (struct ll_adv_set *)&ll_adv;
    struct pdu_adv *pdu = &(adv->adv_data);

    memcpy(data, &pdu->adv_ind.data[0], pdu->len - 6);

	return pdu->len - 6;
}
