// SPDX-License-Identifier: MIT
// Copyright (c) 2026 THE POOM

/**
 * @file pltf_gpio.c
 * @brief GPIO and IRQ platform layer for ESP32.
 */

#include <stdbool.h>

#include "pltf_gpio.h"
#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "rfal_platform.h"

#ifdef DEBUG
#define printf_log(fmt, ...)                                           \
    printf("File: [%s], Line: [%d], Function: [%s]: " fmt "\n", __FILE__, \
            __LINE__, __func__, ##__VA_ARGS__)
#else
#define printf_log(fmt, ...)
#endif

extern TaskHandle_t irq_task_h;

static bool isGPIOInit = false;
static SemaphoreHandle_t lock = NULL;
static SemaphoreHandle_t lockWorker = NULL;

uint8_t pltf_gpio_init(void)
{
    if (isGPIOInit) return 0;

    if (!lock)       lock       = xSemaphoreCreateMutex();
    if (!lockWorker) lockWorker = xSemaphoreCreateMutex();

#ifdef ST25R_RESET_PIN
    gpio_config_t io_reset = {
        .pin_bit_mask = (1ULL << ST25R_RESET_PIN),
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_reset));
    gpio_set_level(ST25R_RESET_PIN, 1);
#endif

#ifdef PLATFORM_LED_FIELD_PIN
    gpio_config_t io_led_field = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_FIELD_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_field));
    gpio_set_level(PLATFORM_LED_FIELD_PIN, 0);
#endif
#ifdef PLATFORM_LED_A_PIN
    gpio_config_t io_led_a = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_A_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_a));
    gpio_set_level(PLATFORM_LED_A_PIN, 0);
#endif
#ifdef PLATFORM_LED_B_PIN
    gpio_config_t io_led_b = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_B_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_b));
    gpio_set_level(PLATFORM_LED_B_PIN, 0);
#endif
#ifdef PLATFORM_LED_F_PIN
    gpio_config_t io_led_f = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_F_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_f));
    gpio_set_level(PLATFORM_LED_F_PIN, 0);
#endif
#ifdef PLATFORM_LED_V_PIN
    gpio_config_t io_led_v = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_V_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_v));
    gpio_set_level(PLATFORM_LED_V_PIN, 0);
#endif
#ifdef PLATFORM_LED_AP2P_PIN
    gpio_config_t io_led_ap2p = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_AP2P_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_ap2p));
    gpio_set_level(PLATFORM_LED_AP2P_PIN, 0);
#endif
#ifdef PLATFORM_LED_RX_PIN
    gpio_config_t io_led_rx = {
        .pin_bit_mask = (1ULL << PLATFORM_LED_RX_PIN),
        .mode         = GPIO_MODE_OUTPUT, .pull_up_en=0, .pull_down_en=0, .intr_type=GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_led_rx));
    gpio_set_level(PLATFORM_LED_RX_PIN, 0);
#endif

    isGPIOInit = true;
    printf_log("GPIO init OK");
    return 0;
}

GPIO_PinState pltf_gpio_read_pin(int port, int pin_no)
{
    (void)port;
    if (!isGPIOInit) {
        uint8_t ret = pltf_gpio_init();
        if (ret != 0) return GPIO_PIN_RESET;
    }
    int level = gpio_get_level((gpio_num_t)pin_no);
    return (level ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/**
 * @brief Internal helper for `pltf_gpio_set_value`.
 *
 * @param[in] port Parameter passed to the function.
 * @param[in] pin_no Parameter passed to the function.
 * @param[in] value Parameter passed to the function.
 * @return void
 */
static void pltf_gpio_set_value(int port, int pin_no, uint8_t value)
{
    (void)port;
    if (!isGPIOInit) {
        uint8_t ret = pltf_gpio_init();
        if (ret != 0) return;
    }
    gpio_set_level((gpio_num_t)pin_no, (value ? 1 : 0));
}

void pltf_gpio_set(int port, int pin_no)
{
    (void)port;
    pltf_gpio_set_value(port, pin_no, GPIO_PIN_SET);
}

void pltf_gpio_clear(int port, int pin_no)
{
    (void)port;
    pltf_gpio_set_value(port, pin_no, GPIO_PIN_RESET);
}

void pltf_protect_interrupt_status(void)
{
    if (lock) xSemaphoreTake(lock, portMAX_DELAY);
}

void pltf_unprotect_interrupt_status(void)
{
    if (lock) xSemaphoreGive(lock);
}

void pltf_protect_worker(void)
{
    if (lockWorker) xSemaphoreTake(lockWorker, portMAX_DELAY);
}

void pltf_unprotect_worker(void)
{
    if (lockWorker) xSemaphoreGive(lockWorker);
}

/**
 * @brief Internal helper for `st25r_gpio_isr`.
 *
 * @param[in] arg Parameter passed to the function.
 * @return void IRAM_ATTR
 */
static void IRAM_ATTR st25r_gpio_isr(void *arg)
{
    (void)arg;
#ifdef DEBUG
    esp_rom_printf("IRQ received\n");
#endif
    if (irq_task_h) {
        BaseType_t hpw = pdFALSE;
        vTaskNotifyGiveFromISR(irq_task_h, &hpw);
        if (hpw) portYIELD_FROM_ISR();
    }
}

uint8_t pltf_gpio_interrupt_init(void)
{
#ifndef ST25R_INT_PIN
    printf_log("ST25R_INT_PIN not defined; skipping IRQ initialization");
    return 0;
#else
    if (!isGPIOInit) {
        uint8_t ret = pltf_gpio_init();
        if (ret != 0) return ret;
    }

    gpio_config_t io_int = {
        .pin_bit_mask = (1ULL << ST25R_INT_PIN),
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_POSEDGE
    };
    ESP_ERROR_CHECK(gpio_config(&io_int));

    static bool isr_installed = false;
    static bool handler_added = false;
    if (!isr_installed) {
        ESP_ERROR_CHECK(gpio_install_isr_service(0));
        isr_installed = true;
    }
    if (!handler_added) {
        ESP_ERROR_CHECK(gpio_isr_handler_add((gpio_num_t)ST25R_INT_PIN, st25r_gpio_isr, NULL));
        handler_added = true;
    }

    printf_log("IRQ initialized on GPIO %d", (int)ST25R_INT_PIN);
    return 0;
#endif
}
