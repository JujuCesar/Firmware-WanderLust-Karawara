#include "unity.h"
#include "qmc5883l.h"

// Mock global
qmc5883l_data_t mock_mag;

void test_qmc5883l_should_return_valid_data(void) {
    mock_mag.mag_x = 10.0f;
    mock_mag.mag_y = 20.0f;
    mock_mag.mag_z = 30.0f;

    qmc5883l_data_t data;
    qmc5883l_read(&data);

    TEST_ASSERT_EQUAL_FLOAT(10.0f, data.mag_x);
    TEST_ASSERT_EQUAL_FLOAT(20.0f, data.mag_y);
    TEST_ASSERT_EQUAL_FLOAT(30.0f, data.mag_z);
}

void test_qmc5883l_should_handle_negative_values(void) {
    mock_mag.mag_x = -5.0f;

    qmc5883l_data_t data;
    qmc5883l_read(&data);

    TEST_ASSERT_EQUAL_FLOAT(-5.0f, data.mag_x);
}