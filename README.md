# TL740D 9-Axis UART Decoder

[![License: MIT](https://img.shields.io/badge/license-MIT-blue)](LICENSE) ![UART](https://img.shields.io/badge/STM32-UART-1769aa) [![Sponsor AndiArvy](https://img.shields.io/badge/GitHub%20Sponsors-AndiArvy-ea4aaa?logo=githubsponsors)](https://github.com/sponsors/AndiArvy)

Decode the RION TL740D 32-byte, 9-axis output format. The decoder validates the output command, length, checksum, and BCD digits before publishing a sample.

## Hardware and installation

1. Compile `TL740D.c` as C11 or newer and add this directory to your include path. The decoder has no HAL dependency.
2. Select the sensor's 9-axis output format, also called STD4. Match the UART settings to the sensor. The RION manual lists 115200 baud, 8 data bits, no parity, and one stop bit as the default.
3. Connect the sensor through the appropriate electrical interface for its variant. RS-232 and RS-485 models need their matching transceivers. A TTL variant needs STM32-compatible logic levels and a common ground.
4. Allow the sensor to initialize while stationary. Collect a full packet starting at `68 1F` in hexadecimal. [RION TL740D manual](https://www.rioninclinometer.com/photo/rioninclinometer/document/91164/TL740D%20ANGULAR%20GYRO%20SENSOR.pdf)

## Usage

```c
#include "TL740D.h"

static GYRO_S latest_imu;

bool IMU_OnFrame(const uint8_t *bytes, size_t length)
{
    return TL740D_Decode(&latest_imu, bytes, length);
}
```

Pass a stable, frame-aligned buffer from your UART receive path. `TL740D_Decode()` returns `false` for an invalid or incomplete frame and preserves the previous result. For a receive-to-idle callback that supplies arbitrary chunks, collect bytes across callbacks before decoding.

| Result fields | Units |
| --- | --- |
| `roll`, `pitch`, `yaw` | Radians |
| `acc_x`, `acc_y`, `acc_z` | g, from the signed BCD values scaled by 0.001 |
| `gyro_x`, `gyro_y`, `gyro_z` | Radians per second |

Multiply acceleration in g by `G` for m/s². Earlier driver versions scaled acceleration by 0.01. Adjust any downstream compensation that depended on the old factor.

`get_gyro()` accepts a complete 32-byte frame with an arbitrary circular-buffer start index and preserves the input. `H2D()`, `calculate()`, and `deg2rad()` are retained as compatibility helpers. `calculate()` converts a three-byte signed BCD field in hundredths, which suits angles and angular rates. Prefer `TL740D_Decode()` for packets because acceleration uses thousandths and all fields are validated together.

## Sponsorship and license

Support maintenance through [GitHub Sponsors](https://github.com/sponsors/AndiArvy). The source is available under the [MIT license](LICENSE).
