# Firmware notes

## Wi-Fi controller sketch

File: `firmware/wifi-controller/walking-wifi.ino`

### Startup sequence

1. Configure the built-in LED pin as an output.
2. Start serial logging at `115200` baud.
3. Start an ESP32 soft access point with the configured SSID and password.
4. Initialize I2C with `Wire.begin()`.
5. Check whether an I2C device acknowledges at `0x40`.
6. If the PCA9685 is found, initialize it, set the oscillator frequency to `27 MHz`, and set PWM frequency to `50 Hz`.
7. Print the access-point IP address and start the HTTP server.

The Wi-Fi sketch sets `pcaConnected` and checks it before running the four movement routines. If the PCA9685 is not detected, web requests still reach the server, but movement calls are skipped.

### HTTP request handling

The server accepts a client and reads the incoming HTTP request line character by character. It checks for the route suffixes `/W`, `/S`, `/A`, `/D`, `/H`, and `/L`. When the request headers end, it responds with the simple control page.

### LED behavior

The page includes LED ON and LED OFF buttons. These change `LED_BUILTIN`; if the ESP32 board definition does not provide `LED_BUILTIN`, the sketch uses GPIO `2` as a fallback.

## Standalone turn-test sketch

File: `firmware/standalone-turn-test/standalone-turn-test.ino`

The standalone sketch initializes I2C and checks the PCA9685 at `0x40`. If detected, it initializes the driver at `27 MHz` and `50 Hz`. Its main loop repeatedly executes `turnRight()` with five one-second phases. It does not start a Wi-Fi access point or HTTP server.

The repository version includes one defensive adjustment: the main loop only calls `turnRight()` when the PCA9685 was detected. If no driver is found during setup, the loop waits one second repeatedly; the sketch does not retry the I2C detection after startup.

## Libraries and board support

The code includes the ESP32 Wi-Fi/network headers, `Wire.h`, and `Adafruit_PWMServoDriver.h`. Install the Adafruit PWM Servo Driver library through the Arduino Library Manager. Use an ESP32 Arduino core release that includes the `NetworkClient` and `NetworkServer` interfaces referenced by the Wi-Fi sketch.

The original archive does not identify the exact ESP32 core version, Arduino IDE version, or Adafruit library version used during development. Those versions should be recorded after a successful local build.

## Code observations

- Unused Wi-Fi headers and network credential declarations were removed from the standalone actuator-test sketch.
- Unused variables and the unused `<cmath>` include were removed from the sketches during repository cleanup.
- The `pcaConnected` flag is used to guard movement calls in the Wi-Fi sketch.
- The sketches do not specify I2C GPIO pins in `Wire.begin()`.
