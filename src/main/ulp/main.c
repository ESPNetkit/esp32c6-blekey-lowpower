/*
 * SPDX-FileCopyrightText: 2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */

/* ESP32C6 BLEKey Low Power Project - LP Core Program
 *
 * This LP Core program runs continuously and handles:
 * - GPIO2 wakeup: Immediate response to button press
 * - Timer wakeup: 30-second periodic wakeup for BLE scanning
 * 
 * The LP Core never exits main() and maintains persistent state across
 * main CPU sleep/wake cycles.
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

// Shared variables in RTC slow memory (persistent across all cycles)
// These counters show LP Core activity across main CPU sleep/wake cycles
uint32_t gpio_wakeup_count = 0;       // Count of GPIO wakeup events
uint32_t timer_wakeup_count = 0;      // Count of timer wakeup events 
uint32_t total_wakeup_count = 0;      // Total wakeup events handled by LP Core
uint32_t wakeup_reason = 0;           // Current wakeup reason: 0=init, 1=GPIO, 2=Timer
uint32_t lp_core_cycle_count = 0;     // LP Core main loop cycles (for debugging)

/* Timer interrupt handler */
void LP_CORE_ISR_ATTR ulp_lp_core_lp_timer_intr_handler(void)
{
    ulp_lp_core_lp_timer_intr_clear();
    
    // Increment counters
    timer_wakeup_count++;
    total_wakeup_count++;
    wakeup_reason = 2; // Timer wakeup
    
    // Set next timer wakeup (30 seconds)
    ulp_lp_core_lp_timer_set_wakeup_time(TIMER_PERIOD_US);
    
    // Wake up main processor
    ulp_lp_core_wakeup_main_processor();
}

int main(void)
{
    // Initialize LP Core (this runs only once when LP Core starts)
    wakeup_reason = 0; // Initial startup
    
    // Enable timer interrupts
    ulp_lp_core_intr_enable();
    ulp_lp_core_lp_timer_set_wakeup_time(TIMER_PERIOD_US);
    ulp_lp_core_lp_timer_intr_enable(true);
    
    // Wake up main processor for initial setup
    ulp_lp_core_wakeup_main_processor();
    
    // Main LP Core loop - runs forever, never exits
    while (1) {
        // Clear any pending GPIO interrupts
        ulp_lp_core_gpio_clear_intr_status();
        
        // Check if GPIO2 is pressed (low)
        if (ulp_lp_core_gpio_get_level(WAKEUP_PIN) == 0) {
            // GPIO2 is low (button pressed)
            gpio_wakeup_count++;
            total_wakeup_count++;
            wakeup_reason = 1; // GPIO wakeup
            
            // Wake up main processor immediately
            ulp_lp_core_wakeup_main_processor();
            
            // Wait for button release to avoid multiple triggers
            while (ulp_lp_core_gpio_get_level(WAKEUP_PIN) == 0) {
                // Busy wait until button is released
                for (volatile int i = 0; i < 1000; i++);
            }
        }
        
        // Increment cycle counter for debugging
        lp_core_cycle_count++;
        
        // Wait for interrupts (Timer or GPIO)
        // LP Core will wake up on timer interrupt or GPIO change
        asm volatile("wfi");
    }
    
    // This should never be reached
    return 0;
}
