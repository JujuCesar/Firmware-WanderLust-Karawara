#include "qmc5883l.h"
#include <Wire.h>

#define QMC5883L_ADDR 0x0D

#define REG_X_LSB 0x00
#define REG_CONTROL 0x09

static void write_register(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(QMC5883L_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

static void read_bytes(uint8_t reg, uint8_t *buffer, uint8_t length) {
    Wire.beginTransmission(QMC5883L_ADDR);
    Wire.write(reg);
    Wire.endTransmission(false);

    Wire.requestFrom(QMC5883L_ADDR, length);
    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = Wire.read();
    }
}

void qmc5883l_init(void) {
    Wire.begin();

    // Continuous mode, 200Hz, 2G range, OSR=512
    write_register(REG_CONTROL, 0x1D);
}

void qmc5883l_read(qmc5883l_data_t *data) {
    uint8_t raw[6];
    read_bytes(REG_X_LSB, raw, 6);

    int16_t x = (raw[1] << 8) | raw[0];
    int16_t y = (raw[3] << 8) | raw[2];
    int16_t z = (raw[5] << 8) | raw[4];

    // Conversão simples (escala depende config)
    data->mag_x = (float)x;
    data->mag_y = (float)y;
    data->mag_z = (float)z;
}