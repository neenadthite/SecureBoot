/*
 * boot.c
 *
 *  Created on: Aug 6, 2026
 *      Author: 141584
 */
#include <stdint.h>
#include <stdbool.h>
#include "image.h"
#include "boot.h"
#include "stm32f4xx_hal.h"


/*********************************************
 * Function to jump from Bootloader to Application *
 *********************************************/
void Boot_JumpToApplication(void)
{
    uint32_t appStack;
    uint32_t appEntry;

    typedef void (*Application_t)(void);
    Application_t Application;

    appStack = *(volatile uint32_t *)APP_START_ADDR;
    appEntry = *(volatile uint32_t *)(APP_START_ADDR + 4);

    if ((appStack < 0x20000000U) ||
        (appStack > 0x20020000U))
    {
        printf("Invalid Stack\r\n");
        while(1);
    }

    if ((appEntry < APP_START_ADDR) ||
        (appEntry > 0x08080000U))
    {
        printf("Invalid Reset Vector\r\n");
        while(1);
    }

    __disable_irq();

    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    HAL_DeInit();

    SCB->VTOR = APP_START_ADDR;

    __set_MSP(appStack);

    Application = (Application_t)appEntry;

    Application();
}


/***********************************************
 * Image Header Validator Function
************************************************/

bool Image_IsValidHeader(const image_header_t *hdr)
{
    if (hdr->magic != IMAGE_MAGIC)
        return false;

    if (hdr->image_size == 0)
        return false;

    if (hdr->image_size > 0x78000)
        return false;

    return true;
}
