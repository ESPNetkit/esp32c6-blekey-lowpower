/*
 * SPDX-FileCopyrightText: 2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */

/* ESP32C6 BLEKey Low Power Project - LP Core Program
 *
 * This LP Core program handles both GPIO button wakeup and timer-based wakeup:
 * - GPIO2 wakeup: Immediate response to button press (handled by hardware and main CPU config)
 * - Timer wakeup: 30-second periodic wakeup for BLE scanning
 */

#include <stdint.h>
#include <stdbool.h>
#include "ulp_lp_core.h"
#include "ulp_lp_core_utils.h"
#include "ulp_lp_core_gpio.h"
#include "ulp_lp_core_interrupts.h"
#include "ulp_lp_core_lp_timer_shared.h"

#define WAKEUP_PIN 2
#define TIMER_PERIOD_US (30 * 1000000)  // 30 seconds in microseconds

// Shared variables in RTC slow memory (persistent across LP Core restarts)
// These variables retain their values even when LP Core program restarts
uint32_t gpio_wakeup_count = 0;
uint32_t timer_wakeup_count = 0;
uint32_t wakeup_reason = 0;  // 0: unknown, 1: GPIO, 2: Timer

/* Timer interrupt handler */
void LP_CORE_ISR_ATTR ulp_lp_core_lp_timer_intr_handler(void)
{
    ulp_lp_core_lp_timer_intr_clear();
    timer_wakeup_count++;
    wakeup_reason = 2; // Timer wakeup
    
    // Set next timer wakeup (30 seconds)
    ulp_lp_core_lp_timer_set_wakeup_time(TIMER_PERIOD_US);
    
    // Wake up main processor
    ulp_lp_core_wakeup_main_processor();
}

int main(void)
{
    // Check GPIO state to determine if this is a GPIO wakeup
    if (ulp_lp_core_gpio_get_level(WAKEUP_PIN) == 0) {
        // GPIO2 is low (button pressed)
        gpio_wakeup_count++;
        wakeup_reason = 1; // GPIO wakeup
        
        // Clear GPIO interrupt status
        ulp_lp_core_gpio_clear_intr_status();
        
        // Wake up main processor immediately and exit
        ulp_lp_core_wakeup_main_processor();
        return 0;
    }
    
    // This is timer initialization or timer wakeup
    // Enable timer interrupts
    ulp_lp_core_intr_enable();
    ulp_lp_core_lp_timer_set_wakeup_time(TIMER_PERIOD_US);
    ulp_lp_core_lp_timer_intr_enable(true);
    
    // Wake up main processor for initialization
    ulp_lp_core_wakeup_main_processor();
    
    // Clear any pending GPIO interrupts
    ulp_lp_core_gpio_clear_intr_status();
    
    // Wait for interrupts (Timer or GPIO)
    while (1) {
        asm volatile("wfi");
    }

    return 0;
}
