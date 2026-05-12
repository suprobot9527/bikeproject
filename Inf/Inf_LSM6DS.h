#ifndef __INF_LSM6DS_H__
#define __INF_LSM6DS_H__ 
#include "lsm6dsm_reg.h"
#include "i2c.h"
#include "FreeRTOS.h"
#include "task.h"


typedef struct{
    int16_t acc_x; //x轴加速度
    int16_t acc_y; //y轴加速度
    int16_t acc_z; //z轴加速度

    int16_t gyro_x; //x轴角速度
    int16_t gyro_y; //y轴角速度
    int16_t gyro_z; //z轴角速度
}AccGyro;

extern AccGyro accgyro;
void Inf_LSM6DS_Init(void);
void Inf_LSM6DS_GetAccGyro();
#endif