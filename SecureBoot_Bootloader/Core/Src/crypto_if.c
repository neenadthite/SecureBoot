/*
 * crypto_if.c
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */
#include "crypto_if.h"

#include "cmox_crypto.h"
#include "hash/cmox_hash.h"
#include "hash/cmox_sha256.h"

bool Crypto_Init(void)
{
    return true;
}

bool Crypto_SHA256(const uint8_t *data, size_t length, uint8_t digest[32])
{
    cmox_sha256_handle_t sha_ctx;
    cmox_hash_retval_t ret;
    size_t digest_len;
    cmox_sha256_construct(&sha_ctx);

    ret = cmox_hash_init((cmox_hash_handle_t *)&sha_ctx);
    if (ret != CMOX_HASH_SUCCESS)
    {
        return false;
    }
    ret = cmox_hash_append((cmox_hash_handle_t *)&sha_ctx, data, length);
    if (ret != CMOX_HASH_SUCCESS)
    {
        cmox_hash_cleanup((cmox_hash_handle_t *)&sha_ctx);
        return false;
    }
    ret = cmox_hash_generateTag((cmox_hash_handle_t *)&sha_ctx, digest, &digest_len);
    if (ret != CMOX_HASH_SUCCESS)
    {
        cmox_hash_cleanup((cmox_hash_handle_t *)&sha_ctx);
        return false;
    }
    cmox_hash_cleanup((cmox_hash_handle_t *)&sha_ctx);
    return (digest_len == CMOX_SHA256_SIZE);
}
