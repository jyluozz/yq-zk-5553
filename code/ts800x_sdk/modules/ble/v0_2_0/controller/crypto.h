#ifndef _CRYPTO_H_
#define _LL_ADV_H_

#include "base/bt_common.h"


uint32_t le_crypt(int enc, uint8_t *key, uint8_t *iv, uint8_t *ctr, uint16_t header, uint8_t *pkt);

void bt_rand(void *buf, size_t len);

int bt_encrypt_le(const uint8_t key[16], const uint8_t plaintext[16], uint8_t enc_data[16]);

int bt_encrypt_be(const uint8_t key[16], const uint8_t plaintext[16], uint8_t enc_data[16]);

int bt_encrypt_sk(const uint8_t key[16], const uint8_t plaintext[16],
		  uint8_t enc_data[16]);

#endif /* _LL_ADV_H_ */