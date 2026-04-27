#ifndef QMC5883L_H
#define QMC5883L_H

#include <stdint.h>

typedef struct {
    float mag_x;
    float mag_y;
    float mag_z;
} qmc5883l_data_t;

void qmc5883l_init(void);
void qmc5883l_read(qmc5883l_data_t *data);

#endif