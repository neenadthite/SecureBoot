/*
 * image.h
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */

#ifndef INC_IMAGE_H_
#define INC_IMAGE_H_

#ifndef IMAGE_H
#define IMAGE_H

#include <stdint.h>
#include <stdbool.h>

#define IMAGE_MAGIC    0x53424F54UL    /* "SBOT" */

typedef struct
{
    uint32_t magic;            // Magic number
    uint32_t header_size;
    uint32_t header_version;   // Header format version
    uint32_t image_version;    // Firmware version
    uint32_t image_size;       // Application size in bytes
    uint8_t sha256[32];

    uint8_t reserved[16];

    uint32_t flags;
    uint8_t signature[64];     // ECDSA P-256 Signature
    uint8_t reserved2[120];

} image_header_t;

#endif

#endif /* INC_IMAGE_H_ */
