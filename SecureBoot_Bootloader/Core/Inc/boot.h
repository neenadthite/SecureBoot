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

#define APP_HEADER_ADDR      0x08008000UL
#define APP_START_ADDR       (APP_HEADER_ADDR + sizeof(image_header_t))

void Boot_JumpToApplication(void);

#endif

#endif /* INC_BOOT_H_ */
