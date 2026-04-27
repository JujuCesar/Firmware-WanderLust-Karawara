#include "unity.h"
#include "mpu6050.h"

// Mock global
mpu6050_data_t mock_imu;

void test_mpu6050_should_return_valid_data(void) {
    mock_imu.acc_x = 1.0f;
    mock_imu.acc_y = 2.0f;
    mock_imu.acc_z = 3.0f;

    mock_imu.gyro_x = 0.1f;
    mock_imu.gyro_y = 0.2f;
    mock_imu.gyro_z = 0.3f;

    mpu6050_data_t data;
    mpu6050_read(&data);

    TEST_ASSERT_EQUAL_FLOAT(1.0f, data.acc_x);
    TEST_ASSERT_EQUAL_FLOAT(2.0f, data.acc_y);
    TEST_ASSERT_EQUAL_FLOAT(3.0f, data.acc_z);

    TEST_ASSERT_EQUAL_FLOAT(0.1f, data.gyro_x);
    TEST_ASSERT_EQUAL_FLOAT(0.2f, data.gyro_y);
    TEST_ASSERT_EQUAL_FLOAT(0.3f, data.gyro_z);
}

void test_mpu6050_should_handle_zero_values(void) {
    mock_imu.acc_x = 0;
    mock_imu.acc_y = 0;
    mock_imu.acc_z = 0;

    mpu6050_data_t data;
    mpu6050_read(&data);

    TEST_ASSERT_EQUAL_FLOAT(0.0f, data.acc_x);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, data.acc_y);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, data.acc_z);
}

void test_mpu6050_should_copy_all_fields(void) {
    mock_imu.acc_x = 5.0f;
    mock_imu.gyro_z = 9.0f;

    mpu6050_data_t data;
    mpu6050_read(&data);

    TEST_ASSERT_EQUAL_FLOAT(5.0f, data.acc_x);
    TEST_ASSERT_EQUAL_FLOAT(9.0f, data.gyro_z);
}