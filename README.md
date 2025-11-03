📦 Mini Automation Prototype — Ultrasonic-Driven Proximity System

💡 A compact Arduino prototype using an HC-SR04 ultrasonic sensor, 74HC595 shift register LED bar, RGB LED, buzzer, and continuous-rotation servo to demonstrate proximity-triggered automation with stable power delivery.

📜 Project Overview

This build is a small automation demonstrator designed for portfolio presentation.
📏 It detects object proximity, gives graded visual feedback via an LED bar and RGB LED, 🔊 sounds audible alerts with varying cadence, and actuates a continuous-rotation servo only when an object is within range.
🔋 The design includes 100 µF electrolytic and 0.1 µF ceramic capacitors to smooth voltage dips and suppress high-frequency noise, preventing LED ghosting and servo jitter.

✨ Features

📏 Distance sensing using HC-SR04 with timeout protection.
💡 4-level LED bar via 74HC595 shift register.
🌈 RGB status LED (common cathode) for quick zone indication.
🔊 Buzzer alerts with cadence increasing as objects approach.
⚙️ Continuous-rotation servo idle when no object is detected, speeds up in closer zones.
🔋 Power stabilization using capacitors for consistent servo and LED performance.

🛠 Bill of Materials

🖥 Arduino UNO (or compatible)
📏 HC-SR04 ultrasonic sensor
🔢 74HC595 shift register
💡 8 × LEDs + 220 Ω resistors
🌈 RGB LED (common cathode) + 3 × 220 Ω resistors
⚙️ Continuous-rotation servo (e.g., MG90S)
🔊 Buzzer (active or passive)
🔋 0.1 µF ceramic capacitor
🔋 100 µF electrolytic capacitor (≥ 16 V rating)
🔌 Jumper wires & breadboard

🔌 Wiring Summary

📏 Ultrasonic Sensor

TRIG → D8
ECHO → D9
VCC → 5 V
GND → GND

🔢 74HC595 Shift Register

Serial Data Input/DS (pin 14) → D10
Shift Clock Pin/SH_CP (pin 11) → D12
Storage Clock Pin/ST_CP (pin 12) → D11
Master Reset/MR(pin 10) → 5 V
Output Enable/OE(pin 13) → GND
VCC → 5 V
GND → GND
Q0-Q7 → LEDs

🌈 RGB LED (Common Cathode)

Cathode → GND
R → resistor → D2
G → resistor → D3
B → resistor → D4

🔊 Buzzer

+  → D6
-  → GND

⚙️ Servo

Signal → D5
V+ → 5 V
GND → common GND

🔋 Capacitors

100 µF electrolytic across 5 V and GND near servo V+ pin.
0.1 µF ceramic across 5 V and GND near both servo and 74HC595 VCC pin.




⚙️ Functional Description

-📏 The ultrasonic read uses a 30 ms timeout — if no echo is detected, the system assumes "far" and idles.

Far (> 30 cm) → LED bar OFF, RGB idle, buzzer silent, servo stopped.
Zone 1 (21–30 cm) → 1 column ON, RGB red, servo slow, buzzer slow.
Zone 2 (11–20 cm) → 2 columns ON, RGB blue, servo faster, buzzer medium.
Zone 3 (6–10 cm) → 3 columns ON, RGB green, servo even faster, buzzer faster.
Zone 4 (≤ 5 cm) → All LEDs ON, RGB purple, servo fastest, buzzer fastest.



✅ Testing Checklist

✋ Wave hand at different ranges — verify LED bar, RGB color, servo speed, and buzzer cadence match zone logic.
⚙️ Check that servo is stopped when no object is detected.




🚀 Real-World Applications of the Mini Automation Prototype

1️⃣ Automated Corridor Lighting & Door System 🏢🚪💡
- A prototype for energy-efficient building automation, where motion/proximity triggers both lighting and door access.

How the prototype components map to the real system:
- 📡 Ultrasonic sensor → Detects a person approaching the corridor.
- 💡 LED bar (via shift register) → Represents corridor lights turning on progressively as the person moves forward.
- ⚙️ Servo motor → Represents an automated sliding/hinged door opening when the person reaches the doorway.
- 🔔 Buzzer → Plays a short confirmation tone when the door opens, signaling successful detection and operation.
- 🔋 Capacitors → Used for noise suppression and stable servo operation in the circuit.


Real-world benefit
-  Saves energy by only activating lights and doors when needed, improving building efficiency and user experience.



2️⃣ Wireless Vehicle Gate Entry System 🚗🔐🚧
- A prototype for a secure, automated vehicle gate where a transmitter in the car pairs with a receiver at the gate.

How the prototype components map to the real system:
- 📡 Ultrasonic sensor → Simulates detecting a vehicle as it approaches the gate area.
- 💡 Shift register + LEDs → Represents the status indicator lights on the gate post (e.g., standby, detecting vehicle, opening               gate).
- ⚙️ Servo motor → Represents the gate arm or sliding mechanism moving to allow vehicle entry.
- 🔔 Buzzer → Plays a confirmation tone when the gate opens after successful pairing.
- 🔋 Capacitors → Maintain stable operation and prevent signal interference.

Wireless pairing in the real system
- 📡 The car would have a small RF transmitter (or Bluetooth/NFC tag) that sends a unique signal.
- 📶 The gate post contains the receiver module that authenticates the signal before triggering the motor to open.
- ✅ Only pre-paired vehicles can trigger the gate, ensuring security.

Real-world benefit: Fast, convenient, and secure vehicle access without manual input or stopping for authentication.
