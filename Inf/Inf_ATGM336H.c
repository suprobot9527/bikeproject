#include "Inf_ATGM336H.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// 定义常量，使用 f 后缀明确指定为 float 类型
const float PI_F = 3.14159265f;
const float A_F  = 6378245.0f;          // 长半轴
const float EE_F = 0.0066934216f;       // 偏心率平方

//接收定位数据的缓冲
uint8_t loc_buff[LOC_BUFF_MAX_SIZE] = "$GNGGA,070822.000,2237.65851,N,11350.18518,E,1,05,25.5,30.2,M,-9.6,M,,*58$GNGLL,2237.65851,N,11350.18518,E,070822.000,A,A*49$GNGSA,A,3,05,12,25,,,,,,,,,,25.5,25.5,25.5,1*02$GNGSA,A,3,10,13,,,,,,,,,,,25.5,25.5,25.5,4*05$GPGSV,3,1,11,05,54,263,24,06,32,098,,09,20,043,,11,68,061,,0*61$GPGSV,3,2,11,12,14,237,17,13,23,176,,15,05,204,,19,08,152,,0*60$GPGSV,3,3,11,20,75,327,,25,13,265,23,29,28,314,,0*51$BDGSV,2,1,05,08,64,301,,10,47,216,15,13,56,283,10,27,59,133,,0*78$BDGSV,2,2,05,38,72,326,,0*48$GNRMC,070822.000,A,2237.65851,N,11350.18518,E,0.81,359.02,020624,,,A,V*02$GNVTG,359.02,T,,M,0.81,N,1.51,K,A*22$GNZDA,070822.000,02,06,2024,00,00*47$GPTXT,01,01,01,ANTENNA OPEN*25";
//缓冲中数据的长度
volatile uint16_t loc_len = 0;
/**
 * @brief 串口中断回调[遇到空闲帧会进来]
 * 
 * @param size 
 */
void Inf_ATGM336H_Callback( uint16_t size ){
    if (size >= LOC_BUFF_MAX_SIZE) {
        size = LOC_BUFF_MAX_SIZE - 1;
    }

    loc_len = size;
    // 确保接收数据始终可按C字符串安全解析
    loc_buff[size] = '\0';
    //再次开始下一次接收
    HAL_UARTEx_ReceiveToIdle_IT(&huart2, loc_buff, LOC_BUFF_MAX_SIZE);
}

/* 由 stm32f4xx_it.c 中的 HAL_UARTEx_RxEventCallback 间接调用。 */
void Int_ATGM336H_GetSize(uint16_t sizes)
{
    Inf_ATGM336H_Callback(sizes);
}
/**
 * @brief 发送指令
 * 
 * @param cmd 待发送的指令 [ PCAS04,3 ]
 * @param size 指令的长度
 */
static void Inf_ATGM336H_Send(uint8_t* cmd, uint8_t size ){

    uint8_t crccode = 0;
    //计算校验码
    for(uint8_t i=0;i < size ; i++){
        crccode^=cmd[i];
    }

    //$PCAS04,3*1A\r\n
    //拼接指令
    uint8_t datas[30] = {0};
    sprintf((char*)datas,"$%s*%X\r\n",cmd,crccode );

    //发送
    HAL_UART_Transmit(&huart2, datas, strlen((char*)datas), 1000);
}

void Inf_ATGM336H_Init(void){

    //开启串口接收
    HAL_UARTEx_ReceiveToIdle_IT(&huart2, loc_buff, LOC_BUFF_MAX_SIZE);

    //指定GPS芯片模式: BD+GPS双模式
    Inf_ATGM336H_Send("PCAS04,3", 8);
    //指定定位频率[1s一次定位数据]
    Inf_ATGM336H_Send("PCAS02,1000",11);

}


// 判断是否在中国境外
bool is_out_of_china_f(float lat, float lon) {
    if (lon < 72.004f || lon > 135.05f) return true;
    if (lat < 0.8293f || lat > 55.8271f) return true;
    return false;
}

static float transform_lat_f(float x, float y) {
    float ret = -100.0f + 2.0f * x + 3.0f * y + 0.2f * y * y + 0.1f * x * y + 0.2f * sqrtf(fabsf(x));
    ret += (20.0f * sinf(6.0f * x * PI_F) + 20.0f * sinf(2.0f * x * PI_F)) * 2.0f / 3.0f;
    ret += (20.0f * sinf(y * PI_F) + 40.0f * sinf(y / 3.0f * PI_F)) * 2.0f / 3.0f;
    ret += (160.0f * sinf(y / 12.0f * PI_F) + 320.0f * sinf(y * PI_F / 30.0f)) * 2.0f / 3.0f;
    return ret;
}

static float transform_lon_f(float x, float y) {
    float ret = 300.0f + x + 2.0f * y + 0.1f * x * x + 0.1f * x * y + 0.1f * sqrtf(fabsf(x));
    ret += (20.0f * sinf(6.0f * x * PI_F) + 20.0f * sinf(2.0f * x * PI_F)) * 2.0f / 3.0f;
    ret += (20.0f * sinf(x * PI_F) + 40.0f * sinf(x / 3.0f * PI_F)) * 2.0f / 3.0f;
    ret += (150.0f * sinf(x / 12.0f * PI_F) + 300.0f * sinf(x / 30.0f * PI_F)) * 2.0f / 3.0f;
    return ret;
}

/**
 * WGS-84 坐标转 GCJ-02 (单精度版)
 */
void wgs84_to_gcj02_f(float wgs_lat, float wgs_lon, float *gcj_lat, float *gcj_lon) {
    if (is_out_of_china_f(wgs_lat, wgs_lon)) {
        *gcj_lat = wgs_lat;
        *gcj_lon = wgs_lon;
        return;
    }

    float d_lat = transform_lat_f(wgs_lon - 105.0f, wgs_lat - 35.0f);
    float d_lon = transform_lon_f(wgs_lon - 105.0f, wgs_lat - 35.0f);
    
    float rad_lat = wgs_lat / 180.0f * PI_F;
    float magic = sinf(rad_lat);
    magic = 1.0f - EE_F * magic * magic;
    float sqrt_magic = sqrtf(magic);
    
    d_lat = (d_lat * 180.0f) / ((A_F * (1.0f - EE_F)) / (magic * sqrt_magic) * PI_F);
    d_lon = (d_lon * 180.0f) / (A_F / sqrt_magic * cosf(rad_lat) * PI_F);
    
    *gcj_lat = wgs_lat + d_lat;
    *gcj_lon = wgs_lon + d_lon;
}


