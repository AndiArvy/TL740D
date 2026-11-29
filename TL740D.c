/* TL740D 9-axis decoder. Copyright (c) 2023 AndiArvy. */
#include "TL740D.h"
#include <string.h>

enum { FRAME_START = 0x68, OUTPUT_COMMAND = 0x84 };

uint8_t H2D(uint8_t byte)
{
    return (uint8_t)((byte >> 4) * 10U + (byte & 0x0fU));
}

static int32_t signed_bcd(const uint8_t *bytes)
{
    int32_t magnitude = (int32_t)(bytes[0] & 0x0fU) * 10000 +
                        (int32_t)H2D(bytes[1]) * 100 + H2D(bytes[2]);
    return (bytes[0] & 0x10U) != 0U ? -magnitude : magnitude;
}

float calculate(uint8_t *buf)
{
    return (float)signed_bcd(buf) * 0.01f;
}

float deg2rad(float deg)
{
    return deg * (float)(M_PI / 180.0);
}

bool TL740D_Decode(GYRO_S *gyro, const uint8_t *frame, size_t length)
{
    if (gyro == NULL || frame == NULL || length != TL740D_FRAME_SIZE ||
        frame[0] != FRAME_START || frame[1] != TL740D_FRAME_SIZE - 1U ||
        frame[3] != OUTPUT_COMMAND) {
        return false;
    }

    uint8_t sum = 0;
    for (size_t i = 1; i < TL740D_FRAME_SIZE - 1U; ++i) {
        sum = (uint8_t)(sum + frame[i]);
    }
    if (sum != frame[TL740D_FRAME_SIZE - 1U]) {
        return false;
    }

    int32_t values[9];
    for (size_t i = 0; i < 9U; ++i) {
        const uint8_t *field = frame + 4U + 3U * i;
        if (field[0] > 0x19U || (field[0] & 0x0fU) > 9U ||
            (field[1] >> 4) > 9U || (field[1] & 0x0fU) > 9U ||
            (field[2] >> 4) > 9U || (field[2] & 0x0fU) > 9U) {
            return false;
        }
        values[i] = signed_bcd(field);
    }

    const float centidegrees_to_radians = (float)(M_PI / 18000.0);
    *gyro = (GYRO_S){
        .roll = (float)values[0] * centidegrees_to_radians,
        .pitch = (float)values[1] * centidegrees_to_radians,
        .yaw = (float)values[2] * centidegrees_to_radians,
        .acc_x = (float)values[3] * 0.001f,
        .acc_y = (float)values[4] * 0.001f,
        .acc_z = (float)values[5] * 0.001f,
        .gyro_x = (float)values[6] * centidegrees_to_radians,
        .gyro_y = (float)values[7] * centidegrees_to_radians,
        .gyro_z = (float)values[8] * centidegrees_to_radians
    };
    return true;
}

void get_gyro(GYRO_S *gyro, uint8_t buf[TL740D_FRAME_SIZE])
{
    if (gyro == NULL || buf == NULL || TL740D_Decode(gyro, buf, TL740D_FRAME_SIZE)) {
        return;
    }

    for (size_t offset = 1; offset < TL740D_FRAME_SIZE; ++offset) {
        if (buf[offset] == FRAME_START &&
            buf[(offset + 1U) % TL740D_FRAME_SIZE] == TL740D_FRAME_SIZE - 1U) {
            uint8_t frame[TL740D_FRAME_SIZE];
            memcpy(frame, buf + offset, TL740D_FRAME_SIZE - offset);
            memcpy(frame + TL740D_FRAME_SIZE - offset, buf, offset);
            if (TL740D_Decode(gyro, frame, sizeof(frame))) {
                return;
            }
        }
    }
}
