#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "i2c.h"

#endif /* INC_MPU6050_H_ */

typedef struct {
    float ax, ay, az; // 加速度 (單位: g)
    float gx, gy, gz; // 角速度 (單位: °/s)
} mpu6050_data_t;

void MPU6050_Init(void);

void MPU6050_Read(mpu6050_data_t *data);

uint32_t MPU_FilterToPWM(const mpu6050_data_t *data);