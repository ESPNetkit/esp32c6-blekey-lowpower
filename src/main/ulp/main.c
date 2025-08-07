/*
 * SPDX-FileCopyrightText: 2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */

/* ESP32C6 BLEKey Low Power Project - LP Core Program
 *
 * This LP Core program handles both GPIO button wakeup and timer-based wakeup:
 * - GPIO2 wakeup: Immediate response to button press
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

// Shared variables to track wakeup reason
uint32_t gpio_wakeup_count = 0;
uint32_t timer_wakeup_count = 0;
uint32_t wakeup_reason = 0;  // 0: unknown, 1: GPIO, 2: Timer

/* Timer interrupt handler */
void LP_CORE_ISR_ATTR ulp_lp_core_lp_timer_intr_handler(void)
{
    ulp_lp_core_lp_timer_intr_clear();
    timer_wakeup_count++;
    wakeup_reason = 2; // Timer wakeup
    
    // Set next timer wakeup
    ulp_lp_core_lp_timer_set_wakeup_time(TIMER_PERIOD_US);
    
    // Wake up main processor
    ulp_lp_core_wakeup_main_processor();
}

int main(void)
{
    // Check if wakeup was caused by GPIO
    if (ulp_lp_core_gpio_get_level(WAKEUP_PIN) == 0) {
        // GPIO2 is low (button pressed)
        gpio_wakeup_count++;
        wakeup_reason = 1; // GPIO wakeup
        
        // Clear GPIO interrupt status
        ulp_lp_core_gpio_clear_intr_status();
        
        // Wake up main processor immediately
        ulp_lp_core_wakeup_main_processor();
    } else {
        // Check if this is first boot or timer wakeup
        if (timer_wakeup_count == 0 && gpio_wakeup_count == 0) {
            // First boot - initialize timer
            wakeup_reason = 0; // Initial startup
            
            // Enable interrupts
            ulp_lp_core_intr_enable();
            
            // Set up timer for first wakeup
            ulp_lp_core_lp_timer_set_wakeup_time(TIMER_PERIOD_US);
            ulp_lp_core_lp_timer_intr_enable(true);
            
            // Wake up main processor for initial setup
            ulp_lp_core_wakeup_main_processor();
        }
    }
    
    // Clear any pending GPIO interrupts before returning to sleep
    ulp_lp_core_gpio_clear_intr_status();

    return 0;
}
