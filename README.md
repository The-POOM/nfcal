# NFC Component

This component provides the NFC foundation for the project.

Its goal is to offer a reusable NFC layer that can be used by different applications such as card reading, device discovery, tag interaction, testing tools, or future emulation features. The component is designed to keep the hardware-specific details separated from the higher-level NFC logic, making it easier to extend, maintain, and reuse across the system.

## Purpose

- Provide a common NFC base for the project.
- Support reader-oriented workflows such as polling, detection, and interaction with nearby NFC devices.
- Serve as a scalable base for future features such as advanced protocol handling, testing utilities, and emulation-oriented modes.
- Keep the design modular so platform details, low-level radio handling, and higher-level NFC behaviour remain cleanly separated.

## Design Goals

- **Reusable**: intended to be shared by multiple applications and interfaces.
- **Modular**: structured to isolate platform integration, transceiver control, and NFC protocol logic.
- **Portable**: designed so hardware-specific adaptation stays contained.
- **Maintainable**: clear separation of responsibilities makes future changes safer.
- **Extensible**: suitable as a base for adding more NFC capabilities over time.

## Structure

```text
components/nfc
├── CMakeLists.txt
├── include/
│   ├── pltf/
│   ├── st25/
│   └── rfal/
└── src/
    ├── pltf/
    ├── st25/
    └── rfal/
````

## High-Level Architecture

The component is organized into three main layers:

* **Platform layer**
  Handles board and system integration such as timing, interrupts, synchronization, and hardware access glue.

* **Transceiver layer**
  Provides the interface to the NFC frontend and manages low-level radio operations.

* **Protocol layer**
  Builds the higher-level NFC behaviour required for discovery, activation, and communication.

This separation allows applications to use NFC features without depending directly on low-level details.

## What This Component Enables

This component is intended to support workflows such as:

* discovering nearby NFC devices,
* activating and interacting with tags or cards,
* building CLI or application-level NFC tools,
* serving as the base for reader mode,
* preparing the path for future listen/emulation capabilities.

## Reader-Oriented Flow

At a high level, the component is designed to support a flow like this:

1. Initialize the NFC subsystem.
2. Start polling for nearby devices.
3. Detect and identify available targets.
4. Activate the selected target.
5. Exchange data with the device.
6. Stop or return to idle.

## Future Direction

The component is meant to grow into a general NFC subsystem for the project, not just a single-purpose driver.
That means it can later serve as the base for:

* richer application-level NFC features,
* diagnostic and debugging tools,
* protocol experimentation,
* listen/emulation modes,
* broader support for different NFC use cases.

## Summary

In short, this component is the NFC backbone of the project: a modular and reusable base intended to make NFC features easier to integrate, expand, and maintain over time.

