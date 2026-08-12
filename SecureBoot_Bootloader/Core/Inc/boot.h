/*
 * boot.h
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */

#ifndef INC_BOOT_H_
#define INC_BOOT_H_

#ifndef BOOT_H
#define BOOT_H

#include "stm32f4xx_hal.h"

#define APP_HEADER_ADDR      0x08010000UL
#define APP_START_ADDR       (APP_HEADER_ADDR + sizeof(image_header_t))
#define SECONDARY_START_ADDR 0x08004000UL
#define SECONDARY_END_ADDR   0x08010000UL

void Boot_JumpToApplication(void);

#endif

#endif /* INC_BOOT_H_ */
