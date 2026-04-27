#include "mpu6050.h"

#ifndef TEST
#include <Wire.h>
#endif

#define MPU6050_ADDR 0x68

#define REG_PWR_MGMT_1 0x6B
#define REG_ACCEL_XOUT_H 0x3B

static void write_register(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

static void read_bytes(uint8_t reg, uint8_t *buffer, uint8_t length) {
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);

    Wire.requestFrom(MPU6050_ADDR, length);
    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = Wire.read();
    }
}

void mpu6050_init(void) {
    Wire.begin();
    write_register(REG_PWR_MGMT_1, 0x00); // Wake up sensor
}

void mpu6050_read(mpu6050_data_t *data) {
    uint8_t raw[14];
    read_bytes(REG_ACCEL_XOUT_H, raw, 14);

    int16_t acc_x = (raw[0] << 8) | raw[1];
    int16_t acc_y = (raw[2] << 8) | raw[3];
    int16_t acc_z = (raw[4] << 8) | raw[5];

    int16_t gyro_x = (raw[8] << 8) | raw[9];
    int16_t gyro_y = (raw[10] << 8) | raw[11];
    int16_t gyro_z = (raw[12] << 8) | raw[13];

    // Conversões padrão (sensibilidade default)
    data->acc_x = acc_x / 16384.0f;
    data->acc_y = acc_y / 16384.0f;
    data->acc_z = acc_z / 16384.0f;

    data->gyro_x = gyro_x / 131.0f;
    data->gyro_y = gyro_y / 131.0f;
    data->gyro_z = gyro_z / 131.0f;
}