/* TL740D 9-axis decoder. Copyright (c) 2023 AndiArvy. */
#ifndef INC_TL740D_H_
#define INC_TL740D_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TL740D_FRAME_SIZE 32U
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define G 9.80665

typedef struct {
    float roll, pitch, yaw;       /* Radians */
    float acc_x, acc_y, acc_z;    /* g */
    float gyro_x, gyro_y, gyro_z;  /* Radians per second */
} GYRO_S;

bool TL740D_Decode(GYRO_S *gyro, const uint8_t *frame, size_t length);

uint8_t H2D(uint8_t byte);
float calculate(uint8_t *buf);
float deg2rad(float deg);

/* Compatibility wrapper for a 32-byte, possibly rotated frame. */
void get_gyro(GYRO_S *gyro, uint8_t buf[TL740D_FRAME_SIZE]);

#ifdef __cplusplus
}
#endif
#endif
