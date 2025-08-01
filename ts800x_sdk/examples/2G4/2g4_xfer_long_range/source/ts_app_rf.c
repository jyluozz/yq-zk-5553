#include "cfg_def_app.h"
#include "ts800x.h"
#include "ts800x_single_2g4.h"

extern void RF_2G4_PrepareStart(void);
extern void RF_2G4_UpdateDesc_TxPkt(void);
extern void RF_2G4_UpdateDesc_RxPkt(void);
extern void cal_autolen_pkt_desc_offset(void);

extern RF_2G4_PARAM_ts rf_2g4_mgr;

void app_set_rf_mode(uint8_t phy, uint8_t is_tx)
{
    switch (phy) {
        case RF_2G4_RATE_2M: {
            rf_2g4_mgr.phyMode = RF_2G4_RATE_2M;
            rf_2g4_mgr.fecMode = 0;
            rf_2g4_mgr.preambleLen = 2;
            break;
        }
        case RF_2G4_RATE_S2: {
            rf_2g4_mgr.phyMode = RF_2G4_RATE_S2;
            rf_2g4_mgr.preambleLen = 10;
            rf_2g4_mgr.fecMode = is_tx ? 3 : 0;
            break;
        }
        case RF_2G4_RATE_S8: {
            rf_2g4_mgr.phyMode = RF_2G4_RATE_S8;
            rf_2g4_mgr.preambleLen = 10;
            rf_2g4_mgr.fecMode = is_tx ? 2 : 0;
            break;
        }
        default:
            rf_2g4_mgr.phyMode = RF_2G4_RATE_1M;
            rf_2g4_mgr.fecMode = 0;
            rf_2g4_mgr.preambleLen = 1;
            break;
    }
#ifdef TS_2G4_EN_AUTO_LEN
    cal_autolen_pkt_desc_offset();
#endif
    RF_2G4_PrepareStart();
    RF_2G4_UpdateDesc_TxPkt();
    RF_2G4_UpdateDesc_RxPkt();
    
    ts2G4_Single_EnWhiten_Tx(1);
    ts2G4_Single_EnWhiten_Rx(1);
}