# nfcal

NFC component for ESP32 based on `RFAL` (ST) with `ST25R3916` as the RF frontend.
This component abstracts the platform layer (`pltf`), integrates RFAL protocols, and exposes transceiver access over I2C.

## Purpose

- Provide a reusable NFC Reader/Listen stack for applications (`poom_nfc`, CLI, etc.).
- Keep a clear split between:
  - `pltf`: ESP32 GPIO/IRQ/timer/locks.
  - `st25`: ST25R3916 chip driver.
  - `rfal`: higher-level NFC protocols and state machine.

## Structure

```text
third-party/nfcal
├── CMakeLists.txt
├── include/
│   ├── pltf/      # ESP32 platform API
│   ├── st25/      # ST25R3916 headers
│   └── rfal/      # RFAL headers
└── src/
    ├── pltf/      # ESP32 implementation (GPIO/IRQ/timer)
    ├── st25/      # ST25R3916 driver implementation
    └── rfal/      # RFAL protocol implementation
```

## Dependencies (CMake)

Defined in `third-party/nfcal/CMakeLists.txt`:

- `driver`
- `esp_timer`
- `i2c`
- `esp_driver_gpio`

Public defines:

- `RFAL_USE_I2C=1`
- `ST25R3916=1`

I2C note:

- The NFC component uses an external I2C provider (`i2c`).
- `st25r3916_com.c` does not call `i2c` directly; it uses platform macros (`platformI2CTx`, `platformI2CRx`, `platformI2CStart`) from `rfal_platform.h`.
- Those platform macros are the layer that maps into the external `i2c` implementation.

## Architecture

```mermaid
flowchart LR
    A[App / CLI / poom_nfc] --> B[RFAL NFC API]
    B --> C[RFAL Protocols<br/>nfca/nfcb/nfcf/nfcv/isodep/t1t/t2t/t4t]
    C --> D[rfal_rfst25r3916.c]
    D --> E[st25r3916*.c]
    E --> H[rfal_platform.h]
    H --> F[i2c]
    F --> G[ST25R3916 HW]

    B -. platform macros .-> H
    H --> I[pltf_gpio.c]
    H --> J[pltf_timer.c]
    I --> K[GPIO + IRQ ISR]
    J --> L[esp_timer]
```

## Reader Flow (scan/poll)

```mermaid
sequenceDiagram
    participant APP as App/CLI
    participant RFAL as rfalNfc*
    participant PLTF as pltf_gpio + pltf_timer
    participant ST25 as st25r3916 + com
    participant TAG as NFC Tag

    APP->>RFAL: init + discover()
    RFAL->>PLTF: init GPIO/IRQ/timers
    RFAL->>ST25: configure RF + start poll
    ST25->>TAG: REQA / polling frames
    TAG-->>ST25: ATQA/UID/SAK/ATS...
    ST25-->>RFAL: RX data + IRQ events
    RFAL-->>APP: device list + activation result
```

## Listen/Emulation Flow (base)

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Configure: set mode/UID/params
    Configure --> StartListen: enable listen mode
    StartListen --> WaitingReader: RF field detect
    WaitingReader --> AntiCollision: REQA/WUPA + SEL
    AntiCollision --> Activated: card selected
    Activated --> DataExchange: APDU / frame exchange
    DataExchange --> Activated
    Activated --> Stop: stop emulation
    Stop --> Idle
```

## Platform API (ESP32)

Headers:

- `include/pltf/pltf_gpio.h`
- `include/pltf/pltf_timer.h`

Main functions:

- GPIO/IRQ:
  - `pltf_gpio_init()`
  - `pltf_gpio_interrupt_init()`
  - `pltf_gpio_read_pin()`
  - `pltf_gpio_set()`
  - `pltf_gpio_clear()`
  - `pltf_protect_interrupt_status()`
  - `pltf_unprotect_interrupt_status()`
  - `pltf_protect_worker()`
  - `pltf_unprotect_worker()`
- Timer:
  - `pltf_timer_get_sys_tick_ms()`
  - `pltf_timer_create()`
  - `pltf_timer_is_expired()`
  - `pltf_timer_destroy()`

## Active RFAL Configuration in This Project

From `include/rfal/rfal_platform.h`:

- Poll technologies enabled: NFC-A/B/F/V.
- `T4T` enabled.
- `ISO-DEP` poll/listen enabled.
- `NFC-DEP` disabled.
- Chip transport: I2C.

## Integration Notes

- IRQ initialization uses `ST25R_INT_PIN` (platform/board macro).
- Concurrent access is guarded with mutexes (`worker` and `irq status`).
- `pltf_gpio.c` and `pltf_timer.c` logs are gated by `#ifdef DEBUG`.
- I2C is routed through platform macros but implemented by the external `i2c` component.

## Quick Validation Checklist

1. Verify I2C wiring and IRQ pin.
2. Confirm `ST25R_INT_PIN` and LED pin macros in board headers.
3. Build `__idf_nfc` and `__idf_nfc_read`.
4. Test app flow: `nfc-core-start` -> `nfc-scan-run` -> `nfc-core-stop`.
