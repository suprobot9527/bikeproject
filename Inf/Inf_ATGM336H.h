#ifndef __INF_ATGM336H_H__
#define __INF_ATGM336H_H__
#include "usart.h"
#include "stdbool.h"

void Inf_ATGM336H_Init(void);

void wgs84_to_gcj02_f(float wgs_lat, float wgs_lon, float *gcj_lat, float *gcj_lon);
#define LOC_BUFF_MAX_SIZE 1024
//接收定位数据的缓冲
extern uint8_t loc_buff[LOC_BUFF_MAX_SIZE];
//缓冲中数据的长度
extern volatile uint16_t loc_len ;


#endif
