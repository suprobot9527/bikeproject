#ifndef __INF_CST816D_H__
#define __INF_CST816D_H__

#include "i2c.h"
#include "Com_Debug.h"
#include "stdbool.h"

//是否触发触摸屏的中断
bool Inf_CST816D_is_interrupt(void);
//读取触摸位置
void Inf_CST816D_read_touch_position(uint16_t *x, uint16_t *y);

#endif /* __INF_CST816D_H__ */
