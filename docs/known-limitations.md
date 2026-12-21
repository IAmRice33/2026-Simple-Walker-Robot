# Known limitations and items to verify

This document separates behavior established by the source files from details that are absent or require a hardware check.

## Software limitations

1. **Blocking motion routines:** all gait and turn functions use `delay()`. The Wi-Fi server cannot process another movement request while a sequence is running.
2. **Single command per key press:** the browser uses `keydown` and a 200 ms debounce. It does not implement continuous key-hold motion or key-up handling.
3. **No stop route:** there is no dedicated emergency-stop or stop endpoint in the web controller.
4. **Fixed open-loop positions:** servo positions are fixed offsets around `center = 90`. There is no encoder feedback, IMU feedback, balance correction, or closed-loop gait control in the supplied firmware.
5. **Calibration is hardware-dependent:** the `100`–`500` count mapping is not verified for every servo. Confirm travel limits before running the mechanism under load.
6. **No angle clamping:** `updateServo()` assumes the requested angle is within an acceptable range.
7. **Core-version dependency:** the Wi-Fi sketch uses `NetworkClient` and `NetworkServer`; the exact ESP32 Arduino core version is not recorded.

## Hardware details not supplied

- Exact ESP32-WROOM board variant and pinout.
- Explicit SDA and SCL pin assignments.
- Servo manufacturer/model and safe pulse-width range.
- Servo power supply voltage/current and regulator part number.
- Full wiring diagram and complete bill of materials.
- Which long/short top and bottom STL variants were used together.
- 3D-print material, orientation, settings, and tolerances.

## Operational cautions

- Test the robot with its legs clear of the ground before allowing it to walk.
- Keep hands and loose wires clear of moving linkages.
- Confirm servo direction and center offsets one channel at a time.
- Use an adequately rated external servo supply and a common ground with the controller.
- Set your own Wi-Fi SSID and password in the controller sketch before uploading.

## Changes made in this repository refresh

- Reorganized files into `firmware/`, `hardware/`, `docs/`, and `media/`.
- Renamed STL and video files to consistent, URL-friendly filenames.
- Added documentation and still frames extracted from the included videos.
- Replaced the Wi-Fi sketch credentials with editable placeholders. Set your own credentials before use.
- Removed unused Wi-Fi declarations from the standalone test sketch and unused variables/includes from both sketches.
- Added a PCA9685-detection guard to the standalone test sketch so it does not issue servo commands when the driver was not detected at startup.

The movement algorithms and servo channel assignments were otherwise retained from the supplied sketches.
