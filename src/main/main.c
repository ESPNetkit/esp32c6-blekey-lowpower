/*
 * SPDX-FileCopyrightText: 2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
/* ESP32C6 BLEKey Low Power Project - Main Application

   This project integrates LP Core GPIO wakeup and timer wakeup functionality
   for a low-power BLE scanning device based on ESP32C6-WROOM-1.

   Project Features:
   - GPIO2 button wakeup (immediate response)
   - 30-second timer wakeup (periodic scanning)
   - Deep sleep power management
   - Dual wakeup source detection
*/

#include <stdio.h>
#include "esp_sleep.h"
#include "driver/rtc_io.h"
#include "ulp_lp_core.h"
#include "ulp_main.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define WAKEUP_PIN 2
#define TIMER_WAKEUP_PERIOD_SEC 30

extern const uint8_t ulp_main_bin_start[] asm("_binary_ulp_main_bin_start");
extern const uint8_t ulp_main_bin_end[]   asm("_binary_ulp_main_bin_end");

static void init_ulp_program(void);

static void wakeup_gpio_init(void)
{
    /* Configure the button GPIO as input, enable wakeup */
    rtc_gpio_init(WAKEUP_PIN);
    rtc_gpio_set_direction(WAKEUP_PIN, RTC_GPIO_MODE_INPUT_ONLY);
    rtc_gpio_pulldown_dis(WAKEUP_PIN);
    rtc_gpio_pullup_en(WAKEUP_PIN);
    rtc_gpio_wakeup_enable(WAKEUP_PIN, GPIO_INTR_NEGEDGE);
}

static void print_wakeup_reason(esp_sleep_wakeup_cause_t wakeup_reason)
{
    switch(wakeup_reason) {
        case ESP_SLEEP_WAKEUP_ULP: 
            printf("Wakeup caused by ULP program (GPIO or Timer)\n"); 
            break;
        case ESP_SLEEP_WAKEUP_TIMER:
            printf("Wakeup caused by timer\n");
            break;
        case ESP_SLEEP_WAKEUP_TOUCHPAD:
            printf("Wakeup caused by touchpad\n");
            break;
        case ESP_SLEEP_WAKEUP_EXT0:
            printf("Wakeup caused by external signal using RTC_IO\n");
            break;
        case ESP_SLEEP_WAKEUP_EXT1:
            printf("Wakeup caused by external signal using RTC_CNTL\n");
            break;
        case ESP_SLEEP_WAKEUP_GPIO:
            printf("Wakeup caused by GPIO\n");
            break;
        case ESP_SLEEP_WAKEUP_UART:
            printf("Wakeup caused by UART\n");
            break;
        default:
            printf("Wakeup was not caused by deep sleep: %d\n", wakeup_reason);
            break;
    }
}

void app_main(void)
{
    /* If user is using USB-serial-jtag then idf monitor needs some time to
    *  re-connect to the USB port. We wait 1 sec here to allow for it to make the reconnection
    *  before we print anything. Otherwise the chip will go back to sleep again before the user
    *  has time to monitor any output.
    */
    vTaskDelay(pdMS_TO_TICKS(1000));

    printf("ESP32C6 BLEKey Low Power Project Starting...\n");
    printf("Configuration: GPIO%d button wakeup, %d-second timer wakeup\n", 
           WAKEUP_PIN, TIMER_WAKEUP_PERIOD_SEC);

    // Initialize GPIO wakeup
    wakeup_gpio_init();

    esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
    print_wakeup_reason(cause);

    /* not a wakeup from ULP, load the firmware */
    if (cause != ESP_SLEEP_WAKEUP_ULP) {
        printf("Not a ULP wakeup, initializing LP Core program...\n");
        init_ulp_program();
        printf("LP Core program initialized successfully\n");
    } else {
        printf("ULP woke up the main CPU!\n");
        
        // 立即读取LP Core共享变量，显示LP Core持续运行状态
        printf("\n=== LP Core持续运行状态分析 ===\n");
        printf("LP Core计数器状态:\n");
        printf("- 当前唤醒原因: %u\n", (unsigned int)(ulp_wakeup_reason & 0xFFFF));
        printf("- GPIO唤醒次数: %u\n", (unsigned int)(ulp_gpio_wakeup_count & 0xFFFF));
        printf("- 定时器唤醒次数: %u\n", (unsigned int)(ulp_timer_wakeup_count & 0xFFFF));
        printf("- 总唤醒事件数: %u\n", (unsigned int)(ulp_total_wakeup_count & 0xFFFF));
        printf("- LP Core循环计数: %u\n", (unsigned int)(ulp_lp_core_cycle_count & 0xFFFF));
        
        // 分析具体唤醒原因
        uint32_t reason = ulp_wakeup_reason & 0xFFFF;
        switch(reason) {
            case 1:
                printf("🔘 唤醒原因: GPIO2按键被按下\n");
                printf("💡 执行动作: 立即进行BLE扫描\n");
                break;
            case 2:
                printf("⏰ 唤醒原因: 30秒定时器到期\n");
                printf("💡 执行动作: 定期BLE设备检查\n");
                break;
            default:
                printf("❓ 唤醒原因: 未知(%u)\n", (unsigned int)reason);
                break;
        }
        printf("📊 LP Core跨周期运行: 主CPU睡眠时LP Core持续监控\n");
        printf("=================================\n\n");
        
        // TODO: Add BLE scanning logic here
        printf("开始BLE扫描检查目标设备...\n");
        vTaskDelay(pdMS_TO_TICKS(5000)); // Simulate BLE scanning
        printf("BLE扫描完成\n");
        
        // 不重新初始化LP Core程序，让它继续运行
        printf("保持LP Core程序运行状态\n");
    }

    /* Go back to sleep, only the ULP will run */
    printf("Entering deep sleep mode...\n");
    printf("Wakeup sources: GPIO%d button press OR %d-second timer\n", 
           WAKEUP_PIN, TIMER_WAKEUP_PERIOD_SEC);

    /* Small delay to ensure the messages are printed */
    vTaskDelay(100 / portTICK_PERIOD_MS);

    // Enable ULP wakeup
    ESP_ERROR_CHECK(esp_sleep_enable_ulp_wakeup());

    esp_deep_sleep_start();
}

static void init_ulp_program(void)
{
    esp_err_t err = ulp_lp_core_load_binary(ulp_main_bin_start, (ulp_main_bin_end - ulp_main_bin_start));
    ESP_ERROR_CHECK(err);

    /* Start the program with LP_IO and timer as wakeup sources */
    ulp_lp_core_cfg_t cfg = {
        .wakeup_source = ULP_LP_CORE_WAKEUP_SOURCE_LP_IO | ULP_LP_CORE_WAKEUP_SOURCE_LP_TIMER,
    };

    err = ulp_lp_core_run(&cfg);
    ESP_ERROR_CHECK(err);
    
    printf("LP Core configured with GPIO and Timer wakeup sources\n");
}
