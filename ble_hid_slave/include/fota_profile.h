/******************************************************************************
 * @file:   fota_profile.h
 * @author: Techstorm Semi Application Team
 * @brief:  fota_profile head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef OTA_PROFILE_H
#define	OTA_PROFILE_H

/******************************************************************************
 Include
 ******************************************************************************/


#ifdef	__cplusplus
extern "C" {
#endif

#define TS_FLASE_BASE_ADDR  		0x10000000
#define TS_FLASE_TOTAL_SIZE 		(256 * 1024)
#define TS_FLASH_TAIL_RS    		(8 * 1024)

#define TS_FOTAS_INFO_OFFSET_SIZE   (4 * 1024)
#define TS_FOTAS_BACKUP_ADDR		0x10020000
#define TS_FOTAS_PAGE_SIZE 			(256)
#define TS_FOTAS_SECTOR_SIZE 		(4096)

#define TS_FOTA_CFG_FLASH_BASE_ADDR	(TS_FLASE_BASE_ADDR + TS_FLASE_TOTAL_SIZE - TS_FLASH_TAIL_RS + TS_FOTAS_INFO_OFFSET_SIZE)
#define TS_FOTAS_BTLD_ADDR			(TS_FOTA_CFG_FLASH_BASE_ADDR + TS_FOTAS_SECTOR_SIZE)


void ts_fota_svc_AddSvcItems(void);
void ts_ota_tx_enable_set(bool tx_enabled);

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* OTA_PROFILE_H */
