/*
 * crypto_if.h
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */

#ifndef INC_CRYPTO_IF_H_
#define INC_CRYPTO_IF_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

bool Crypto_Init(void);

bool Crypto_SHA256(const uint8_t *data,
                   size_t length,
                   uint8_t digest[32]);

#endif /* INC_CRYPTO_IF_H_ */
