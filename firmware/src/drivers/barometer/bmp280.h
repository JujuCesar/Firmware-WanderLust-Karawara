#ifndef BMP280_H
#define BMP280_H

#ifdef __cplusplus
extern "C" {
#endif

void  bmp280_init(void);
float bmp280_read_temperature(void);
float bmp280_read_pressure(void);

#ifdef __cplusplus
}
#endif

#endif