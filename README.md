# Smart Traffic Lights

An Arduino Uno–based smart traffic light controller that combines **automatic IR-sensor-driven** light sequencing with **Bluetooth (HC-06) manual override** from a smartphone or serial terminal.

---

## Hardware

| Component | Model / Spec | Qty |
|---|---|---|
| Microcontroller | Arduino Uno (ATmega328P) | 1 |
| Traffic LEDs | Red / Yellow / Green 5 mm LEDs | 3 |
| Obstacle Sensor | IR proximity module | 1 |
| Buzzer | Active buzzer 5 V | 1 |
| Bluetooth Module | HC-06 (SPP, UART) | 1 |
| Resistors | 1 kΩ + 2 kΩ (voltage divider for HC-06 RX line) | 2 |

---

## Wiring / Pinout

![Smart Traffic Lights schematic](schematic/Smart_Traffic_Lights.jpg)

| Signal | Arduino Pin |
|---|---|
| HC-06 TX → Arduino RX | D2 (via 2 kΩ voltage-divider leg) |
| Arduino TX → HC-06 RX | D3 (via 1 kΩ series resistor) |
| IR Sensor OUT | D4 |
| Red LED | D5 |
| Yellow LED | D6 |
| Green LED | D7 |
| Buzzer (+) | D8 |

> **Voltage divider:** The HC-06 RX pin tolerates 3.3 V max. A 1 kΩ + 2 kΩ divider on D3 → HC-06 RX reduces the 5 V Arduino TX signal to ~3.3 V.

---

## Modes of Operation

### Auto Mode (default, command `A`)
1. If the IR sensor detects a car (OUT = LOW):
   - **Green** ON for 7 s → **Yellow** ON for 3 s → **Red** ON + buzzer
2. If no car is detected: **Red** ON + buzzer (permanent until a car arrives)

### Manual Mode (any command other than `A`)
| Bluetooth Command | Effect |
|---|---|
| `R` | Red ON, buzzer ON |
| `G` | Green ON, buzzer OFF |
| `Y` | Yellow ON, buzzer OFF |
| `A` | Return to Auto Mode |

---

## Software Dependencies

| Library | Source | Note |
|---|---|---|
| `SoftwareSerial` | Arduino AVR core (bundled) | No extra `lib_deps` needed |

---

## Build & Upload

```bash
# Build
pio run

# Build and upload
pio run --target upload

# Open serial monitor (9600 baud)
pio device monitor --baud 9600
```

---

## Usage

1. Power the Arduino Uno via USB or 7–12 V DC jack.
2. Pair your phone with **HC-06** (default PIN: `1234`).
3. Use a Bluetooth serial app (e.g., Serial Bluetooth Terminal) to send single-character commands:
   - `A` — Auto mode (IR sensor driven)
   - `R` / `G` / `Y` — Manual colour override
4. Watch the serial monitor at 9600 baud for live status messages.

---

## File Structure

```
Smart_Traffic_Lights/
├── platformio.ini
├── README.md
├── photos/
│   └── .gitkeep
├── schematic/
│   └── .gitkeep
├── include/
│   ├── config.h             ← pin definitions, timing, command characters
│   ├── traffic_light.h      ← LED control API
│   ├── ir_sensor.h          ← IR obstacle detection API
│   ├── buzzer.h             ← buzzer tone API
│   ├── bluetooth.h          ← HC-06 SoftwareSerial API
│   └── traffic_controller.h ← top-level logic API
└── src/
    ├── main.cpp             ← orchestration only (setup / loop)
    ├── traffic_light.cpp
    ├── ir_sensor.cpp
    ├── buzzer.cpp
    ├── bluetooth.cpp
    └── traffic_controller.cpp
```

---

## License

MIT — free to use, modify, and distribute.
