# Hardware and 3D-printed models

## Electronic architecture

The original README identifies the controller as a FREENOVE ESP32-WROOM board. Both sketches use an Adafruit PCA9685 PWM servo-driver library instance with the default I2C address `0x40`. Six PCA9685 channels are assigned to logical left/right front, middle, and back servo positions.

The video files show the assembled robot with the ESP32 board, servo-driver electronics, wiring, and a regulator mounted on the printed frame. The archive does not provide a complete electrical schematic, wiring pinout, component part numbers, or power specifications.

### Known from the source files

| Item | What is established |
|---|---|
| Controller | FREENOVE ESP32-WROOM is named in the original README |
| Servo controller | PCA9685; code checks I2C address `0x40` |
| PWM update rate | `50 Hz` |
| Oscillator setting | `27,000,000 Hz` in code |
| Servo outputs | Six channels: `15`, `14`, `13`, `0`, `1`, `2` |
| I2C GPIO pins | Not specified; `Wire.begin()` uses board/core defaults |
| Servo model and supply | Not specified in supplied files |
| Regulator model and rating | Not specified in supplied files |

## 3D model inventory

Seven STL mesh exports are included:

| File | Likely role indicated by filename |
|---|---|
| `bottom-layer-long.stl` | Long bottom frame layer |
| `bottom-layer-short.stl` | Short bottom frame layer |
| `top-layer-long.stl` | Long top frame layer |
| `top-layer-short.stl` | Short top frame layer |
| `esp32-holder.stl` | ESP32 mounting holder |
| `regulator-bracket.stl` | Regulator mounting bracket |
| `leg.stl` | Leg geometry |

The role descriptions above are based on the filenames, not a complete CAD assembly. Both long/short frame variants are retained because the original archive included them; the files do not explain which combination was used in the recorded build.

The archive does not include native CAD files, a full assembly, print orientation, material, layer height, infill, supports, or dimensional tolerances. Confirm dimensions and fit in a slicer/CAD tool before printing replacement parts.

## Power and wiring cautions

The source code does not identify the servo supply voltage or current capacity. Do not power multiple servos from the ESP32 3.3 V pin. Use a supply appropriate for the actual servo specifications, connect the servo supply ground to the PCA9685/ESP32 logic ground, and verify polarity before connecting power. Check the PCA9685 module's logic and servo-power terminals against its own documentation.

The ESP32 I2C pins are not specified in firmware. Confirm the SDA and SCL pins for the exact FREENOVE board variant and selected Arduino board definition before wiring.
