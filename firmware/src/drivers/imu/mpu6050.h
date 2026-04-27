#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

#ifndef TEST
#include <Wire.h>
#endif

typedef struct {
    float acc_x;
    float acc_y;
    float acc_z;

    float gyro_x;
    float gyro_y;
    float gyro_z;
} mpu6050_data_t;

#ifdef TEST
// 🔹 Mock controlado pelo teste
extern mpu6050_data_t mock_imu;

static inline void mpu6050_read(mpu6050_data_t *data) {
    *data = mock_imu;
}

static inline void mpu6050_init(void) {}

#else

// 🔹 Implementação real (produção)
void mpu6050_init(void);
void mpu6050_read(mpu6050_data_t *data);

#endif

#endif