/*
 * image.c
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */

#include "image.h"

__attribute__((section(".image_header")))
const image_header_t imageHeader =
{
    .magic = IMAGE_MAGIC,
    .header_version = 1,
    .image_version = 1,
    .image_size = 9564//0x10000      // temporary value
};
