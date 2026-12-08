# Dual-ECU Vehicle Fault Detection & Diagnostic System

A modular, dual-ECU automotive fault-monitoring prototype implemented in Embedded C for ATmega32 microcontrollers. The system demonstrates real-time sensor acquisition, DTC logging to external non-volatile EEPROM, manually operated power-window motors, and an interactive LCD/keypad diagnostic interface over UART.

---

## System Architecture

The project splits system responsibilities across two ATmega32 microcontrollers communicating over a UART bus at 9600 baud (8N1):

```
+------------------------------------+          UART (9600 Baud)          +------------------------------------+
|             HMI ECU                | <================================> |            Control ECU             |
|                                    |                                    |                                    |
| - 4x20 Character LCD               |                                    | - LM35 Temperature Sensor (ADC)    |
| - Matrix Keypad                    |                                    | - HC-SR04 Ultrasonic Distance      |
| - Timer1 (10s UI wait periods)     |                                    | - 2x DC Motors (Power Windows)     |
| - Diagnostic Command Menu          |                                    | - External EEPROM (I2C / TWI)      |
+------------------------------------+                                    +------------------------------------+
```

### Control ECU

- Acquires temperature from the LM35 through the ADC and distance from the ultrasonic sensor through the ICU.
- Controls two power-window motor channels using manual push-button inputs.
- Detects P001 and P002 conditions and appends DTC bytes to external EEPROM.
- Receives HMI requests for live values and stored DTC records.

### HMI ECU

- Displays the diagnostic menu and sensor values on a 4-line LCD.
- Sends operation, live-value, DTC-retrieval, and stop-monitoring commands.
- Receives the complete DTC response before presenting the records in LCD pages.

---

## Diagnostic Trouble Codes (DTC)

| Fault Code | Condition | Trigger Threshold | Recovery / Re-arm Threshold |
| :--- | :--- | :--- | :--- |
| **`DTC_P001`** | Distance hazard | Distance < 10 cm | Distance > 12 cm |
| **`DTC_P002`** | Over-temperature | Temperature > 90°C | Temperature < 88°C |

Each continuous fault occurrence is logged once after a successful EEPROM write. The corresponding fault is re-armed only after its recovery threshold is reached.

The log has **30 byte-sized slots**. Existing slots are scanned during Control ECU startup so previously stored records remain available after a reset. Retrieval scans the full log and ignores erased or unrecognized bytes. When all slots are occupied, new records are not written; the log does not silently overwrite older records. The stored record contains the DTC code only, not a timestamp.

---

## Communication Protocol & Commands

Commands sent from the HMI ECU to the Control ECU:

| Command | Value | Description |
| :--- | :---: | :--- |
| `COMMAND_START_OPERATION` | `0x01` | Initializes the motor driver and ultrasonic sensor, then enables monitoring. |
| `COMMAND_DISPLAY_VALUES` | `0x02` | Requests the latest sensor readings and window states. |
| `COMMAND_RETRIEVE_FAULTS` | `0x03` | Requests the stored DTC records. |
| `COMMAND_STOP_MONITORING` | `0x04` | Disables sensor sampling and new fault logging. |

### Live-value response

The Control ECU starts a live-value response with `REAL_VALUES (0x05)`, followed by a status byte:

- `VALUES_NOT_READY (0x09)`: no sensor sample has been acquired yet.
- `VALUES_READY (0x08)`: followed by temperature (1 byte), distance (2 bytes, most-significant byte first), Window 1 state (1 byte), and Window 2 state (1 byte).

The distance is transmitted as a 16-bit value so values above 255 cm are not truncated. A value of `0xFFFF` means no complete ultrasonic echo was captured; the HMI displays `N/A`, and the Control ECU leaves the P001 fault state unchanged for that sample.

### DTC response

The Control ECU sends zero or more records in this format:

```
DTC_CODE (0x06), DTC_P001 (0x40)
DTC_CODE (0x06), DTC_P002 (0x41)
...
DTC_END (0x45)
```

When no valid DTC records are present, it sends `DTC_CODE, DTC_NO_FAULTS (0x55)` before `DTC_END`. If the EEPROM cannot be read, it sends `DTC_CODE, DTC_STORAGE_ERROR (0x56)` before the end marker. The HMI receives the complete response before showing the records, avoiding keypad waits in the middle of UART reception.

---

## Microcontroller Peripherals & Drivers

- GPIO driver for buttons, motor direction signals, and peripheral pin configuration.
- ADC driver and LM35 temperature sensor driver.
- Timer1 and ICU drivers for timing and ultrasonic echo capture.
- UART driver for communication between the two ECUs.
- TWI/I2C master driver and external EEPROM driver for persistent DTC storage.
- DC motor, ultrasonic, LCD, and keypad drivers.

---

## How to Build & Simulate

1. **Toolchain:** Microchip Studio (Atmel Studio) or an AVR-GCC toolchain with AVR-Libc.
2. **Target MCU:** ATmega32, configured for an 8 MHz clock. Both shared `std_types.h` headers define `F_CPU=8000000UL` by default; a compiler `-DF_CPU=...` setting can override it.
3. **Simulation:** Open the Proteus project in `Final_Project_Proteus_Simulation`. Connect the two ATmega32 UART interfaces using RXD (PD0) and TXD (PD1), and load the corresponding firmware HEX files.

> **Prototype limitation:** This is an educational demonstration, not a production automotive safety system. Validate firmware and motor behavior in simulation or on an isolated, current-limited bench setup before considering any hardware demonstration. The latest source edits have not yet been recompiled or runtime-tested.
