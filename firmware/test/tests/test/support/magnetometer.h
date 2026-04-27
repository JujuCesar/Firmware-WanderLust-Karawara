#ifdef TEST

typedef struct {
    float mag_x;
    float mag_y;
    float mag_z;
} qmc5883l_data_t;

extern qmc5883l_data_t mock_mag;

static inline void qmc5883l_init(void) {}

static inline void qmc5883l_read(qmc5883l_data_t *data) {
    *data = mock_mag;
}

#endif