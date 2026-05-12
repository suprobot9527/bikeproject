#ifndef __INF_PWOR_H__
#define __INF_PWOR_H__

#include "gpio.h"
#include "stdbool.h"
#include "adc.h"
#include "FreeRTOS.h"
#include "task.h"
// 关机
void inf_Pwor_Shutdown(void);
//adc初始化
void inf_Pwor_ADCinit(void);
//获取电压
float inf_Pwor_GetVoltage(void);
//检测当前是否正在充电
bool inf_Pwor_IsCharging(void);
#endif /* __INF_PWOR_H__ */
