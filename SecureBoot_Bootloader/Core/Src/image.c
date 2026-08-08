/*
 * image.c
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */

#include "image.h"

#define IMAGE_HEADER_ADDR 0x08008000UL

const image_header_t *Image_GetHeader(void)
{
    return (const image_header_t *)IMAGE_HEADER_ADDR;
}
