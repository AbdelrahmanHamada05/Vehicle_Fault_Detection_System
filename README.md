# Dual-ECU Vehicle Fault Detection & Diagnostic System

A modular, dual-ECU automotive fault monitoring and diagnostic system implemented in Embedded C for ATmega32 microcontrollers[cite: 1, 2]. The system features real-time sensor data acquisition, automated Diagnostic Trouble Code (DTC) logging to external non-volatile EEPROM, motorized power window controls, and an interactive LCD/Keypad diagnostic interface over UART[cite: 1, 2].

---

## System Architecture

The project splits system responsibilities across two ATmega32 microcontrollers communicating over a UART bus at 9600 baud rate (8N1 configuration)[cite: 1, 2]:

+------------------------------------+          UART (9600 Baud)          +------------------------------------+
|             HMI ECU                | <================================> |            Control ECU             |
|                                    |                                    |                                    |
| - 4x20 Character LCD               |                                    | - LM35 Temperature Sensor (ADC)    |
| - Matrix Keypad                    |                                    | - HC-SR04 Ultrasonic Distance      |
| - Timer1 (10s Timeout Delays)      |                                    | - 2x DC Motors (Power Windows)     |
| - User Diagnostic Command Menu     |                                    | - External EEPROM (I2C / TWI)      |
+------------------------------------+                                    +------------------------------------+

### 1. Control ECU
* **Sensor Acquisition:** Continuously measures engine ambient temperature via LM35 (ADC) and obstacle distance via Ultrasonic sensor[cite: 1].
* **Actuator Management:** Controls dual power window DC motors (Clockwise / Counter-Clockwise / Stop) triggered via manual push-button inputs[cite: 1].
* **Fault Detection Engine:** Evaluates sensor thresholds and writes DTC fault records to External EEPROM over I2C/TWI[cite: 1].
* **Command Interpreter:** Listens for incoming UART request frames from the HMI ECU to initiate operations, report live telemetry, or stream logged DTCs[cite: 1].

### 2. HMI ECU
* **User Interface:** Provides an interactive 4-line LCD interface navigated using a matrix keypad[cite: 2].
* **Timer Management:** Uses ATmega32 Timer1 in Compare Mode with a 1024 prescaler to execute precise 10-second non-blocking diagnostic cycle timeouts[cite: 2].
* **Diagnostic Console:** Allows technicians to send control commands, request live telemetry, retrieve stored error codes, or halt monitoring routines[cite: 1, 2].

---

## Diagnostic Trouble Codes (DTC)

The Control ECU automatically logs critical safety faults to EEPROM starting at base address 0x0000 (up to a maximum of 30 logged events)[cite: 1]:

| Fault Code | Condition | Hazard Trigger Threshold | Recovery / Re-arm Threshold |
| :--- | :--- | :--- | :--- |
| DTC_P001 | Distance Hazard | Obstacle Distance < 10 cm[cite: 1] | Distance > 12 cm[cite: 1] |
| DTC_P002 | Engine Overheat | Temperature > 90°C[cite: 1] | Temperature < 88°C[cite: 1] |

---

## Communication Protocol & Commands

Custom UART protocol frame commands passed between HMI and Control ECUs[cite: 1, 2]:

* **COMMAND_START_OPERATION (0x01):** Initializes motor drivers and ultrasonic sensors to begin continuous fault checking[cite: 1, 2].
* **COMMAND_DISPLAY_VALUES (0x02):** Requests live frame containing Temperature (°C), Distance (cm), Window 1 State, and Window 2 State[cite: 1, 2].
* **COMMAND_RETRIEVE_FAULTS (0x03):** Commands Control ECU to read stored DTCs from EEPROM and transmit them sequentially to the HMI[cite: 1, 2].
* **COMMAND_STOP_MONITORING (0x04):** Disables sensor sampling and fault-logging loops on the Control ECU[cite: 1, 2].

---

## Microcontroller Peripherals & Drivers Used

* **GPIO Driver:** Pin configuration and bidirectional push-button/motor driver signals[cite: 1].
* **ADC Driver:** Analog-to-digital conversion for the LM35 temperature sensor[cite: 1].
* **Timer Driver:** Timer1 Compare Mode initialization for hardware timeouts[cite: 2].
* **UART Driver:** Configurable asynchronous serial communication interface[cite: 1, 2].
* **TWI / I2C Driver:** Master-mode I2C communication operating at 100 kbps for EEPROM operations[cite: 1].
* **External EEPROM Driver:** Byte read/write driver routines for persistent error log storage[cite: 1].
* **Actuator & Sensor Drivers:** DC Motor (PWM speed/direction), Ultrasonic, LCD, and Keypad module drivers[cite: 1, 2].

---

## How to Build & Simulate

1. **Toolchain:** Microchip Studio (Atmel Studio) or AVR-GCC toolchain with AVR-Libc.
2. **Target Microcontroller:** ATmega32 (Clock Frequency: 8.0 MHz)[cite: 1, 2].
3. **Simulation:** Load the generated .hex files into Proteus VSM using two ATmega32 microcontrollers connected via RXD (PD0) and TXD (PD1) pins[cite: 1, 2].
