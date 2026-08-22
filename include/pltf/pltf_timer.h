// SPDX-License-Identifier: MIT
// Copyright (c) 2026 THE POOM

/**
 * @file pltf_timer.h
 * @brief ESP32 timer abstraction used by the NFC stack.
 */

#ifndef PLATFORM_TIMER_H
#define PLATFORM_TIMER_H

#include <stdint.h>
#include <stdbool.h>

/** @brief Return current system tick in milliseconds. */
uint32_t pltf_timer_get_sys_tick_ms(void);

/**
 * @brief Create a software timer handle.
 * @param time Timer duration in milliseconds.
 * @return Timer handle.
 */
uint32_t pltf_timer_create(uint32_t time);

/**
 * @brief Check whether a timer has expired.
 * @param timer Timer handle.
 * @return true if expired, false otherwise.
 */
bool pltf_timer_is_expired(uint32_t timer);

/**
 * @brief Destroy a timer handle.
 * @param timer Timer handle.
 */
void pltf_timer_destroy(uint32_t timer);

/*
 * Backward compatibility aliases. Keep until all call sites migrate to
 * pltf_timer_* naming.
 */
#define platformGetSysTickMs  pltf_timer_get_sys_tick_ms
#define plfTimerCreate        pltf_timer_create
#define plfTimerIsExpired     pltf_timer_is_expired
#define plfTimerDestroy       pltf_timer_destroy

#endif /* PLATFORM_TIMER_H */
