// SPDX-License-Identifier: MIT
// Copyright (c) 2026 THE POOM

/**
 * @file pltf_timer.c
 * @brief Software timer platform layer for ESP32.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "pltf_timer.h"

#include "esp_timer.h"

#define PLT_TIMER_MAX 10U

#ifdef DEBUG
#define printf_log(fmt, ...)                                           \
    printf("File: [%s], Line: [%d], Function: [%s]: " fmt "\n", __FILE__, \
            __LINE__, __func__, ##__VA_ARGS__)
#else
#define printf_log(fmt, ...)
#endif

static esp_timer_handle_t platformTimers[PLT_TIMER_MAX] = {0};

uint32_t pltf_timer_get_sys_tick_ms(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000ULL);
}

/**
 * @brief Internal helper for `timer_handler_wrapper`.
 *
 * @param[in] arg Parameter passed to the function.
 * @return void
 */
static void timer_handler_wrapper(void *arg)
{
    (void)arg;
}

uint32_t pltf_timer_create(uint32_t time_ms)
{
    uint32_t slot = UINT32_MAX;

    for (uint32_t i = 0; i < PLT_TIMER_MAX; i++) {
        if (platformTimers[i] == NULL) { slot = i; break; }
    }
    if (slot >= PLT_TIMER_MAX) {
        printf_log("pltf_timer_create: no free timer slots");
        return 0;
    }

    const esp_timer_create_args_t args = {
        .callback        = timer_handler_wrapper,
        .arg             = (void*)(uintptr_t)slot,
        .dispatch_method = ESP_TIMER_TASK,
        .name            = "plf_tmr"
    };

    esp_err_t err = esp_timer_create(&args, &platformTimers[slot]);
    if (err != ESP_OK) {
        printf_log("esp_timer_create failed (%d)", err);
        platformTimers[slot] = NULL;
        return 0;
    }

    uint64_t usec = (uint64_t)time_ms * 1000ULL;
    err = esp_timer_start_once(platformTimers[slot], usec);
    if (err != ESP_OK) {
        printf_log("esp_timer_start_once failed (%d)", err);
        esp_timer_delete(platformTimers[slot]);
        platformTimers[slot] = NULL;
        return 0;
    }

    return slot + 1U;
}

bool pltf_timer_is_expired(uint32_t handle)
{
    if (handle == 0U) return true;
    uint32_t idx = handle - 1U;
    if (idx >= PLT_TIMER_MAX) {
        printf_log("pltf_timer_is_expired: invalid handle (%lu)", handle);
        return true;
    }
    if (platformTimers[idx] == NULL) return true;
    return !esp_timer_is_active(platformTimers[idx]);
}

void pltf_timer_destroy(uint32_t handle)
{
    if (handle == 0U) return;
    uint32_t idx = handle - 1U;
    if (idx >= PLT_TIMER_MAX) {
        printf_log("pltf_timer_destroy: invalid handle (%lu)", handle);
        return;
    }
    if (platformTimers[idx]) {
        esp_timer_stop(platformTimers[idx]);
        esp_timer_delete(platformTimers[idx]);
        platformTimers[idx] = NULL;
    }
}
