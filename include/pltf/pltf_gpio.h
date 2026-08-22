// SPDX-License-Identifier: MIT
// Copyright (c) 2026 THE POOM

/**
 * @file pltf_gpio.h
 * @brief ESP32 GPIO/IRQ platform abstraction used by NFC stack.
 */

#ifndef PLATFORM_GPIO_H
#define PLATFORM_GPIO_H

/** GPIO pin state. */
typedef enum {
    GPIO_PIN_RESET = 0,
    GPIO_PIN_SET
} GPIO_PinState;

#include <stdint.h>

/**
 * @brief Initialize GPIO resources used by NFC platform layer.
 * @return 0 on success, non-zero on error.
 */
uint8_t pltf_gpio_init(void);

/**
 * @brief Read GPIO pin state.
 * @param port Unused on ESP32, kept for compatibility.
 * @param pin_no GPIO number.
 * @return GPIO_PIN_SET when high, GPIO_PIN_RESET when low.
 */
GPIO_PinState pltf_gpio_read_pin(int port, int pin_no);

/**
 * @brief Initialize NFC interrupt line and ISR handler.
 * @return 0 on success, non-zero on error.
 */
uint8_t pltf_gpio_interrupt_init(void);

/**
 * @brief Set GPIO output high.
 * @param port Unused on ESP32, kept for compatibility.
 * @param pin_no GPIO number.
 */
void pltf_gpio_set(int port, int pin_no);

/**
 * @brief Set GPIO output low.
 * @param port Unused on ESP32, kept for compatibility.
 * @param pin_no GPIO number.
 */
void pltf_gpio_clear(int port, int pin_no);

/** @brief Lock guard for IRQ status shared data. */
void pltf_protect_interrupt_status(void);

/** @brief Unlock guard for IRQ status shared data. */
void pltf_unprotect_interrupt_status(void);

/** @brief Lock guard for RFAL worker serialization. */
void pltf_protect_worker(void);

/** @brief Unlock guard for RFAL worker serialization. */
void pltf_unprotect_worker(void);

#endif /* PLATFORM_GPIO_H */
