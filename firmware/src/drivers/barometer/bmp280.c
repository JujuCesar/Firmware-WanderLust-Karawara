#include "bmp280.h"
#include <Adafruit_BMP280.h>

static Adafruit_BMP280 bmp;

void bmp280_init() {
    if (!bmp.begin(0x76)) {
        // fallback: tenta 0x77 (BMP180 na mesma placa GY-87)
        bmp.begin(0x77);
    }
}

float bmp280_read_temperature() {
    float temp = bmp.readTemperature();
    if (temp > 85.0f || temp < -40.0f) return -999.0f;
    return temp;
}

float bmp280_read_pressure() {
    // readPressure() retorna Pa — dividir por 100 para hPa
    float press = bmp.readPressure() / 100.0f;
    if (press < 300.0f || press > 1100.0f) return -1.0f;
    return press;
}