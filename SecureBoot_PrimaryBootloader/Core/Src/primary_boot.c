/*
 * primary_boot.c
 *
 *  Created on: Aug 13, 2026
 *      Author: 141584
 */


#include "main.h"
#include "primary_boot.h"
#include <stdint.h>

#define SECONDARY_START_ADDR  0x08004000UL
#define SECONDARY_END_ADDR    0x08010000UL

typedef void (*pFunction)(void);

int Primary_ValidateSecondary(void)
{
    uint32_t initial_sp;
    uint32_t reset_handler;

    initial_sp   = *(volatile uint32_t *)SECONDARY_START_ADDR;
    reset_handler = *(volatile uint32_t *)(SECONDARY_START_ADDR + 4U);

    /* Validate initial stack pointer */
    if ((initial_sp < 0x20000000UL) ||
        (initial_sp > 0x2001FFFFUL))
    {
        return 0;
    }

    /* Validate reset handler address */
    reset_handler &= ~1UL;  /* Remove Thumb bit */

    if ((reset_handler < SECONDARY_START_ADDR) ||
        (reset_handler >= SECONDARY_END_ADDR))
    {
        return 0;
    }

    return 1;
}

void Primary_JumpToSecondary(void)
{
    uint32_t secondary_msp;
    uint32_t secondary_reset;

    pFunction Secondary_ResetHandler;

    secondary_msp =
        *(volatile uint32_t *)SECONDARY_START_ADDR;

    secondary_reset =
        *(volatile uint32_t *)(SECONDARY_START_ADDR + 4U);

    Secondary_ResetHandler =
        (pFunction)secondary_reset;

    /*
     * Disable interrupts
     */
    __disable_irq();

    /*
     * Stop SysTick
     */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    /*
     * Set vector table to Secondary
     */
    SCB->VTOR = SECONDARY_START_ADDR;

    __DSB();
    __ISB();

    /*
     * Set Main Stack Pointer
     */
    __set_MSP(secondary_msp);

    __DSB();
    __ISB();

    /*
     * Jump to Secondary Reset_Handler
     */
    Secondary_ResetHandler();
}
