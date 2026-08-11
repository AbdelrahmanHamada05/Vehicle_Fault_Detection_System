# Dual-ECU Vehicle Fault Detection & Diagnostic System

A modular, dual-ECU automotive fault monitoring and diagnostic system implemented in Embedded C for ATmega32 microcontrollers. The system features real-time sensor data acquisition, automated Diagnostic Trouble Code (DTC) logging to external non-volatile EEPROM, motorized power window controls, and an interactive LCD/Keypad diagnostic interface over UART.

---

## System Architecture

The project splits system responsibilities across two ATmega32 microcontrollers communicating over a UART bus at 9600 baud rate (8N1 configuration):

```
+------------------------------------+          UART (9600 Baud)          +------------------------------------+
|             HMI ECU                | <================================> |            Control ECU             |
|                                    |                                    |                                    |
| - 4x20 Character LCD               |                                    | - LM35 Temperature Sensor (ADC)    |
| - Matrix Keypad                    |                                    | - HC-SR04 Ultrasonic Distance      |
| - Timer1 (10s Timeout Delays)      |                                    | - 2x DC Motors (Power Windows)     |
| - User Diagnostic Command Menu     |                                    | - External EEPROM (I2C / TWI)      |
+------------------------------------+                                    +------------------------------------+
```

### 1. Control ECU
* **Sensor Acquisition:** Continuously measures engine ambient temperature via LM35 (ADC) and obstacle distance via Ultrasonic sensor.
* **Actuator Management:** Controls dual power window DC motors (Clockwise / Counter-Clockwise / Stop) triggered via manual push-button inputs.
* **Fault Detection Engine:** Evaluates sensor thresholds and writes DTC fault records to External EEPROM over I2C/TWI.
* **Command Interpreter:** Listens for incoming UART request frames from the HMI ECU to initiate operations, report live telemetry, or stream logged DTCs.

### 2. HMI ECU
* **User Interface:** Provides an interactive 4-line LCD interface navigated using a matrix keypad.
* **Timer Management:** Uses ATmega32 Timer1 in Compare Mode with a 1024 prescaler to execute precise 10-second non-blocking diagnostic cycle timeouts.
* **Diagnostic Console:** Allows technicians to send control commands, request live telemetry, retrieve stored error codes, or halt monitoring routines.

---

## Diagnostic Trouble Codes (DTC)

The Control ECU automatically logs critical safety faults to EEPROM starting at base address `0x0000` (up to a maximum of 30 logged events):

| Fault Code | Condition | Hazard Trigger Threshold | Recovery / Re-arm Threshold |
| :--- | :--- | :--- | :--- |
| **`DTC_P001`** | Distance Hazard | Obstacle Distance < 10 cm | Distance > 12 cm |
| **`DTC_P002`** | Engine Overheat | Temperature > 90°C | Temperature < 88°C |

---

## Communication Protocol & Commands

Custom UART protocol frame commands passed between HMI and Control ECUs:

* **`COMMAND_START_OPERATION` (0x01):** Initializes motor drivers and ultrasonic sensors to begin continuous fault checking.
* **`COMMAND_DISPLAY_VALUES` (0x02):** Requests live frame containing Temperature (°C), Distance (cm), Window 1 State, and Window 2 State.
* **`COMMAND_RETRIEVE_FAULTS` (0x03):** Commands Control ECU to read stored DTCs from EEPROM and transmit them sequentially to the HMI.
* **`COMMAND_STOP_MONITORING` (0x04):** Disables sensor sampling and fault-logging loops on the Control ECU.

---

## Microcontroller Peripherals & Drivers Used

* **GPIO Driver:** Pin configuration and bidirectional push-button/motor driver signals.
* **ADC Driver:** Analog-to-digital conversion for the LM35 temperature sensor.
* **Timer Driver:** Timer1 Compare Mode initialization for hardware timeouts.
* **UART Driver:** Configurable asynchronous serial communication interface.
* **TWI / I2C Driver:** Master-mode I2C communication operating at 100 kbps for EEPROM operations.
* **External EEPROM Driver:** Byte read/write driver routines for persistent error log storage.
* **Actuator & Sensor Drivers:** DC Motor (PWM speed/direction), Ultrasonic, LCD, and Keypad module drivers.

---

## How to Build & Simulate

1. **Toolchain:** Microchip Studio (Atmel Studio) or AVR-GCC toolchain with AVR-Libc.
2. **Target Microcontroller:** ATmega32 (Clock Frequency: 8.0 MHz).
3. **Simulation:** Load the generated `.hex` files into Proteus VSM using two ATmega32 microcontrollers connected via RXD (PD0) and TXD (PD1) pins.
