# Control interface and movement sequences

## Browser controls

The Wi-Fi sketch starts an ESP32 soft access point and an HTTP server on TCP port `80`. It serves a small control page containing keyboard handling and two LED buttons.

| Input | HTTP path | Firmware routine |
|---|---|---|
| `W` | `/W` | `walkForward()` |
| `S` | `/S` | `walkBackward()` |
| `A` | `/A` | `turnLeft()` |
| `D` | `/D` | `turnRight()` |
| LED ON button | `/H` | Sets `LED_BUILTIN` HIGH |
| LED OFF button | `/L` | Sets `LED_BUILTIN` LOW |

The JavaScript listens for `keydown` events and ignores key events that arrive within 200 ms of the previous accepted key event. It does not use key-up events, so holding a key is not a continuously streamed motion command. Each accepted key press requests one complete movement sequence.

The access-point IP address is obtained from `WiFi.softAPIP()` and printed to Serial Monitor. Use the printed value rather than assuming a fixed IP address.

## Servo channel map

The channel constants in both sketches identify the six servo outputs on the PCA9685:

| Logical position | Constant | PCA9685 channel |
|---|---:|---:|
| Left front | `LF` | 15 |
| Left middle | `LM` | 14 |
| Left back | `LB` | 13 |
| Right front | `RF` | 0 |
| Right middle | `RM` | 1 |
| Right back | `RB` | 2 |

These are PCA9685 output-channel numbers, not ESP32 GPIO numbers. The sketches do not contain the ESP32 SDA/SCL GPIO assignments; `Wire.begin()` selects the board/core defaults.

## Pulse conversion

The code defines:

- `SERVOMIN = 100`
- `SERVOMAX = 500`
- PCA9685 frequency = `50 Hz`
- `center = 90` degrees

`updateServo(channel, angle)` converts an angle to a PCA9685 count using linear integer arithmetic:

```cpp
pulse = SERVOMIN + ((SERVOMAX - SERVOMIN) * angle / 180);
pca.setPWM(channel, 0, pulse);
```

This is the project's configured mapping, not a verified calibration for every servo. Servo models differ, so the min/max counts must be checked against the actual actuators and mechanical linkage. The function does not clamp input angles.

## Movement sequence timing

Each movement routine sets an initial pose, moves the front/back servo pair on one side, returns that pair, moves the front/back pair on the other side, then returns that pair. The two middle channels are set in the initial pose and are not subsequently changed within that routine.

In the Wi-Fi sketch, each of the five phases is followed by a `300 ms` delay, giving approximately `1.5 s` of programmed delay per command, excluding communication and processing overhead. The standalone test sketch uses `1000 ms` per phase, or approximately `5 s` of programmed delay per turn cycle.

### Forward

1. Set the initial pose.
2. Move left-front and left-back to their forward offsets.
3. Return the left pair.
4. Move right-front and right-back to their forward offsets.
5. Return the right pair.

### Backward

Uses the same alternating-side pattern, with the front/back pair offsets reversed relative to the forward sequence.

### Left and right turns

The turn routines command opposite fore/aft offsets on the left and right sides. The code uses fixed position values rather than closed-loop heading or position feedback.

## Execution model

Movement functions use `delay()`, so they block the main loop while the sequence runs. During that interval the Wi-Fi sketch does not process another client request. There is no explicit stop endpoint or asynchronous motion scheduler in the supplied implementation.
