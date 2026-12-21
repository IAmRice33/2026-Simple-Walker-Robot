# ESP32 Wi-Fi Controlled Walker Robot

A six-channel servo-controlled walking robot built around an ESP32-WROOM board and a PCA9685 PWM servo driver. The robot uses a browser-based control page hosted by the ESP32 access point. Keyboard input (`W`, `A`, `S`, `D`) requests forward, left, backward, and right movement sequences.

The repository contains two Arduino sketches, seven 3D-printable STL exports, and two demonstration videos. The STL exports and demonstration videos are preserved from the supplied project. The firmware has received limited cleanup for repository publication; the documentation describes only behavior supported by the code and included media.

## Demonstration

![Assembled walker robot](media/walker-overview.jpg)

![Keyboard input used in the browser-control demonstration](media/keyboard-control.jpg)

- [Watch the walker movement demo](media/walker-motion-demo.mp4)
- [Watch the Wi-Fi keyboard control demo](media/wifi-keyboard-control-demo.mp4)

## System overview

```mermaid
flowchart TD
    B[Computer / phone browser] -->|Wi-Fi HTTP requests| E[ESP32-WROOM]
    E -->|I2C| P[PCA9685 PWM driver]
    P -->|PWM channels 0, 1, 2, 13, 14, 15| S[Six servo outputs]
    S --> R[Walker mechanism]
    E -->|GPIO 2, if LED_BUILTIN is not defined| L[On-board LED]
```

The ESP32 runs a Wi-Fi soft access point and an HTTP server on port 80. The PCA9685 is checked at I2C address `0x40`; when detected, it is configured for a 50 Hz servo update frequency. Servo commands are generated on six PCA9685 channels.

## Hardware represented in this repository

| Part | Evidence / role |
|---|---|
| ESP32-WROOM development board | Named in the original README; hosts Wi-Fi access point and control server |
| PCA9685 PWM servo driver | Used by both firmware sketches; expected I2C address `0x40` |
| Six servo outputs | Firmware channel assignments: 15, 14, 13, 0, 1, and 2 |
| 3D-printed frame parts | Seven STL files in [`hardware/models`](hardware/models/) |
| Regulator mounting bracket | Included as an STL; regulator model and electrical ratings are not documented |

Exact servo models, power supply specifications, regulator specifications, wiring pinout, and print settings were not included in the source archive. See [hardware documentation](docs/hardware-and-models.md) before attempting a rebuild.

## Firmware

Two sketches are included:

### 1. Wi-Fi controller

[`firmware/wifi-controller/walking-wifi.ino`](firmware/wifi-controller/walking-wifi.ino)

- Creates a Wi-Fi access point named `Walker-Robot` by default.
- Serves a control page from an HTTP server on port `80`.
- Uses `W`, `A`, `S`, and `D` key presses to request movement sequences.
- Includes page buttons for turning the ESP32 built-in LED on and off.
- Checks for the PCA9685 at address `0x40` before issuing movement commands.

**Before uploading:** change `ssid` and `password` near the top of the sketch. The placeholder password must be replaced with a WPA2 password of at least eight characters. The sketch prints the access-point IP address to the Serial Monitor at `115200` baud; connect to that network and open the printed IP address in a browser.

### 2. Standalone turn test

[`firmware/standalone-turn-test/standalone-turn-test.ino`](firmware/standalone-turn-test/standalone-turn-test.ino)

Initializes the PCA9685 and repeatedly runs the `turnRight()` servo sequence without starting Wi-Fi. This is a basic actuator test, not the browser-controlled application.

## Software requirements

- Arduino IDE or a compatible Arduino build environment.
- ESP32 Arduino core for an ESP32-WROOM-compatible board.
- Adafruit PWM Servo Driver Library (`Adafruit_PWMServoDriver`).
- The ESP32 core version must provide the `NetworkClient` / `NetworkServer` APIs used by the Wi-Fi sketch.

The I2C pins are not explicitly selected in the sketches: both call `Wire.begin()` with no pin arguments. Confirm the default SDA/SCL pins for the selected ESP32 board definition and wire the PCA9685 accordingly.

## Quick start

1. Install the ESP32 board package and the Adafruit PWM Servo Driver library.
2. Connect the PCA9685 to the ESP32 I2C bus and verify the board's SDA/SCL pins.
3. Provide suitable servo power to the PCA9685 servo-power rail. Do not assume the ESP32's 3.3 V pin can power the servos. Connect the ESP32, PCA9685 logic, and servo supply grounds together.
4. Open `firmware/wifi-controller/walking-wifi.ino`.
5. Set your own access-point SSID and password.
6. Select the correct ESP32 board and upload.
7. Open Serial Monitor at `115200` baud, connect a phone or computer to the printed access-point SSID, and browse to the IP printed by the sketch.
8. Press `W`, `A`, `S`, or `D` to request a movement sequence.

Test with the robot supported off the ground first. Verify each servo's direction, mechanical travel, and neutral position before allowing the walker to bear weight.

## Repository layout

```text
simple-walker-robot/
├── README.md
├── firmware/
│   ├── wifi-controller/
│   │   └── walking-wifi.ino
│   └── standalone-turn-test/
│       └── standalone-turn-test.ino
├── hardware/
│   └── models/
│       ├── bottom-layer-long.stl
│       ├── bottom-layer-short.stl
│       ├── esp32-holder.stl
│       ├── leg.stl
│       ├── regulator-bracket.stl
│       ├── top-layer-long.stl
│       └── top-layer-short.stl
├── docs/
│   ├── control-and-gait.md
│   ├── firmware-notes.md
│   ├── hardware-and-models.md
│   └── known-limitations.md
└── media/
    ├── walker-overview.jpg
    ├── keyboard-control.jpg
    ├── walker-motion-demo.mp4
    └── wifi-keyboard-control-demo.mp4
```

## Project status and limitations

The included videos show the assembled robot and a keyboard-control demonstration. The code implements fixed servo-position sequences rather than a continuously updated gait controller. A movement request runs one blocking sequence; the firmware does not implement continuous key-hold motion, a dedicated stop command, speed adjustment, or feedback-based balance control.

Important wiring, power, calibration, and source-version gaps are recorded in [Known limitations](docs/known-limitations.md). The STL files are mesh exports; editable CAD source files and manufacturing settings were not included.

## License

No license was supplied with the original files. Until a license is added, assume the source and model files are copyrighted by their respective owner(s) and do not assume they may be reused or redistributed.
