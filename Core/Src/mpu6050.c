#include "mpu6050.h"
#include "stm32f4xx_hal_i2c.h"
#include "math.h"

#define MPU6050_ADDR (0x68 << 1) // MPU6050 I2C address

#define FILTER_ALPHA   0.2f 
#define SHAKE_MAX_G    2.5f   
#define PWM_MAX_ARR    1000

void MPU6050_Init(void) {
    uint8_t data;

    data = 0x00; // Wake up the MPU6050
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 0x6B, 1, &data, 1, HAL_MAX_DELAY);
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 0x1B, 1, &data, 1, HAL_MAX_DELAY); // Set gyro range to ±250°/s
    HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, 0x1C, 1, &data, 1, HAL_MAX_DELAY); // Set accel range to ±2g
}

void MPU6050_Read(mpu6050_data_t *data) {
    uint8_t buf[14];
    
    HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, 0x3B, 1, buf, 14, HAL_MAX_DELAY);
    
    int16_t raw_ax = (int16_t)(buf[0] << 8 | buf[1]);
    int16_t raw_ay = (int16_t)(buf[2] << 8 | buf[3]);
    int16_t raw_az = (int16_t)(buf[4] << 8 | buf[5]);
    int16_t raw_gx = (int16_t)(buf[8] << 8 | buf[9]);
    int16_t raw_gy = (int16_t)(buf[10] << 8 | buf[11]);
    int16_t raw_gz = (int16_t)(buf[12] << 8 | buf[13]);
    
    data->ax = raw_ax / 16384.0f;
    data->ay = raw_ay / 16384.0f;
    data->az = raw_az / 16384.0f;
    
    data->gx = raw_gx / 131.0f;
    data->gy = raw_gy / 131.0f;
    data->gz = raw_gz / 131.0f;
}

uint32_t MPU_FilterToPWM(const mpu6050_data_t *data) {
    static float filtered_shake = 0.0f;

    float mag = sqrtf(data->ax * data->ax + data->ay * data->ay + data->az * data->az);
    float raw_shake = fabsf(mag - 1.0f);

    filtered_shake = (FILTER_ALPHA * raw_shake) + ((1.0f - FILTER_ALPHA) * filtered_shake);

    float ratio = filtered_shake / SHAKE_MAX_G;
    if (ratio > 1.0f) ratio = 1.0f;
    if (ratio < 0.0f) ratio = 0.0f;

    return (uint32_t)(ratio * PWM_MAX_ARR);
}