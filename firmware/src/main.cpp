#include <Arduino.h>

#include "services/telemetry.h"
#include "drivers/barometer/bmp280.h"
#include "drivers/imu/mpu6050.h"
#include "drivers/magnetometer/qmc5883l.h"
#include "drivers/lora/rfm95.h"
#include <Wire.h>

telemetry_t telemetry;

mpu6050_data_t imu;
qmc5883l_data_t mag;

// Variáveis para leitura a cada 30s
static unsigned long last_tx = 0;
const unsigned long INTERVAL_MS = 30000UL;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Wire.begin(); 

    bmp280_init();
    mpu6050_init();
    qmc5883l_init();
    lora_init();

    telemetry_init(&telemetry);
}

void loop() {


    if (millis() - last_tx >= INTERVAL_MS) {
        last_tx = millis();

    // 🔹 Sensores
    telemetry.temperature = bmp280_read_temperature();
    telemetry.pressure = bmp280_read_pressure();

    mpu6050_read(&imu);
    qmc5883l_read(&mag);

    // 🔹 Atualiza struct de telemetria
    telemetry.acc_x = imu.acc_x;
    telemetry.acc_y = imu.acc_y;
    telemetry.acc_z = imu.acc_z;

    telemetry.gyro_x = imu.gyro_x;
    telemetry.gyro_y = imu.gyro_y;
    telemetry.gyro_z = imu.gyro_z;

    telemetry.mag_x = mag.mag_x;
    telemetry.mag_y = mag.mag_y;
    telemetry.mag_z = mag.mag_z;

    // 🔹 Payload
    char msg[160];
    snprintf(msg, sizeof(msg),
             "T:%.2f P:%.2f ACC:%.2f,%.2f,%.2f G:%.2f,%.2f,%.2f M:%.2f,%.2f,%.2f",
             telemetry.temperature,
             telemetry.pressure,
             telemetry.acc_x, telemetry.acc_y, telemetry.acc_z,
             telemetry.gyro_x, telemetry.gyro_y, telemetry.gyro_z,
             telemetry.mag_x, telemetry.mag_y, telemetry.mag_z);

    Serial.println(msg);

    lora_send(msg);
    }
}