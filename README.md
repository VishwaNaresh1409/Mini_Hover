# Mini Hover 🚁

A PlatformIO-based ESP32 firmware project for testing and controlling the motors of a **mini hovercraft**. The project drives two DC motors (an inflator and a thrust motor) via a TB6612FNG dual motor driver, plus a servo motor for steering — all from a single ESP32 microcontroller.

---

## Features

- **Inflator Motor Control** — Runs forward, reverse, and speed ramp tests on the inflation fan motor
- **Thrust Motor Control** — Runs the same test sequence on the thrust/propulsion motor
- **Servo Steering Test** — Sweeps a steering servo from 0° to 180° and back
- **Serial Diagnostics** — Detailed test progress is printed to the Serial Monitor at 115200 baud
- **Automatic Test Loop** — Cycles through all three motor tests continuously with configurable delays

---

## Hardware Requirements

| Component | Details |
|---|---|
| Microcontroller | ESP32 Dev Module |
| Motor Driver | TB6612FNG Dual DC Motor Driver |
| Motors | 2× DC Motors (Inflator + Thrust) |
| Servo | 1× Standard servo (50 Hz, 500–2400 µs pulse range) |
| Power Supply | Appropriate voltage for your motors (separate from ESP32 logic supply) |

---

## Wiring / Pin Connections

| ESP32 Pin | Connected To |
|---|---|
| GPIO 2 | TB6612FNG IN1 — Inflator Motor |
| GPIO 4 | TB6612FNG IN2 — Inflator Motor |
| GPIO 5 | TB6612FNG PWM — Inflator Motor |
| GPIO 6 | TB6612FNG IN1 — Thrust Motor |
| GPIO 8 | TB6612FNG IN2 — Thrust Motor |
| GPIO 7 | TB6612FNG PWM — Thrust Motor |
| GPIO 18 | Servo Signal Pin |
| GPIO 19 | TB6612FNG STBY (Standby — pull HIGH to enable) |

> **Note:** Connect TB6612FNG VCC to 3.3V or 5V from the ESP32, VM to your motor power supply voltage, and ensure all grounds are tied together.

---

## Software & Dependencies

- **Framework:** Arduino (via PlatformIO)
- **Platform:** Espressif32
- **Library:** [`madhephaestus/ESP32Servo`](https://github.com/madhephaestus/ESP32Servo) — handles servo PWM timer allocation on ESP32 automatically

---

## Getting Started

### Prerequisites

- [PlatformIO](https://platformio.org/) installed (VS Code extension or CLI)
- ESP32 board and all hardware connected as described above

### Build & Upload

1. Clone this repository:
   ```bash
   git clone https://github.com/VishwaNaresh1409/Mini_Hover.git
   cd Mini_Hover
   ```

2. Open the project in VS Code with PlatformIO, or use the CLI:
   ```bash
   pio run --target upload
   ```

3. Open the Serial Monitor at **115200 baud** to observe test output:
   ```bash
   pio device monitor
   ```

---

## How It Works

Once powered on, the firmware runs an infinite test loop in `loop()`:

1. **Inflator Motor Test** — runs forward at full speed → brakes → runs reverse at full speed → brakes → ramps speed up → ramps speed down
2. **2-second pause**
3. **Thrust Motor Test** — same sequence as above
4. **2-second pause**
5. **Servo Test** — sweeps from 0° → 180° → 0°
6. **5-second pause**, then the cycle restarts

All steps are reported over USB Serial for easy debugging.

---

## Project Structure

```
Mini_Hover/
├── src/
│   └── main.cpp        # Main firmware — motor test logic
├── include/            # Project header files (currently unused)
├── lib/                # Project-specific libraries (currently unused)
├── test/               # Unit test directory (currently unused)
└── platformio.ini      # PlatformIO build configuration
```

---

## Configuration

Key pin assignments and timing can be adjusted at the top of `src/main.cpp`:

```cpp
#define INFLATOR_PIN1   2
#define INFLATOR_PIN2   4
#define INFLATOR_PWM    5

#define THRUST_PIN1     6
#define THRUST_PIN2     8
#define THRUST_PWM      7

#define SERVO_PIN       18
#define STANDBY_PIN     19
```

Servo pulse width range is set in `setup()`:
```cpp
steeringServo.attach(SERVO_PIN, 500, 2400); // min 500µs, max 2400µs
```

---

## License

This project is open source. Feel free to use and adapt it for your own hovercraft builds.

---

## Author

**VishwaNaresh1409** — [GitHub](https://github.com/VishwaNaresh1409)
