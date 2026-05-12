#include "Inf_LSM6DS.h"

#define DEV_ADDR_W 0xD4
#define DEV_ADDR_R 0xD5

AccGyro accgyro;
int32_t Inf_LSM6DS_ReadReg(void * handle, uint8_t reg, uint8_t * datas, uint16_t len){

    return (int32_t)HAL_I2C_Mem_Read((I2C_HandleTypeDef*)handle, DEV_ADDR_R,reg, I2C_MEMADD_SIZE_8BIT,datas, len, 1000);
}

int32_t Inf_LSM6DS_WriteReg(void * handle, uint8_t reg, const uint8_t * datas, uint16_t len){
    return (int32_t)HAL_I2C_Mem_Write((I2C_HandleTypeDef*)handle, DEV_ADDR_W,reg, I2C_MEMADD_SIZE_8BIT,(uint8_t *)datas, len, 1000);
}

stmdev_ctx_t ctx = {
    .handle = &hi2c1, //i2c句柄
    .read_reg = Inf_LSM6DS_ReadReg, //读寄存器函数
    .write_reg = Inf_LSM6DS_WriteReg,
    .mdelay = vTaskDelay,
};
void Inf_LSM6DS_Init(void){

    //读取ID 验证通信
    uint8_t id = 0;
    lsm6dsm_device_id_get(&ctx,&id);

    if(id != LSM6DSM_ID){
        return;
    }

    //复位
    lsm6dsm_reset_set(&ctx, PROPERTY_ENABLE);

    //等待复位完成
    while(1){
        lsm6dsm_reset_get(&ctx, &id);
        if( id == PROPERTY_DISABLE ){
            break;
        }
    }

    //配置加速度量程
    lsm6dsm_xl_full_scale_set(&ctx, LSM6DSM_8g);
    lsm6dsm_xl_data_rate_set(&ctx, LSM6DSM_XL_ODR_12Hz5);
    //配置角速度量程
    lsm6dsm_gy_full_scale_set(&ctx, LSM6DSM_2000dps);
    lsm6dsm_gy_data_rate_set(&ctx, LSM6DSM_GY_ODR_12Hz5);
}

void Inf_LSM6DS_GetAccGyro(){

    //读取加速度和角速度
    int16_t accArr[3] = {0};
    lsm6dsm_acceleration_raw_get(&ctx, accArr);
    int16_t gyroArr[3] = {0};
    lsm6dsm_angular_rate_raw_get(&ctx, gyroArr);


    accgyro.acc_x = lsm6dsm_from_fs8g_to_mg(accArr[0]);
    accgyro.acc_y = lsm6dsm_from_fs8g_to_mg(accArr[1]);
    accgyro.acc_z = lsm6dsm_from_fs8g_to_mg(accArr[2]);

    accgyro.gyro_x = gyroArr[0];
    accgyro.gyro_y = gyroArr[1];
    accgyro.gyro_z = gyroArr[2];

    
}