#include "inf_CST816D.h"

#define CST816D_I2C_ADDRESS_READ 0x2B

bool flag_interrupt = false;
void Inf_CST816D_IRQHandler(void)
{
    flag_interrupt = true;
}
//读取CST816D寄存器
void Inf_CST816D_read_register(uint8_t reg, uint8_t *data, uint16_t size)
{
    HAL_I2C_Mem_Read(&hi2c2, CST816D_I2C_ADDRESS_READ, reg, I2C_MEMADD_SIZE_8BIT, data, size, 1000);
}
//是否触发触摸屏的中断
bool Inf_CST816D_is_interrupt(void){
    if (flag_interrupt)
    {
        flag_interrupt = false;
        return true;
    }
    return false;
    
}
//读取触摸位置
void Inf_CST816D_read_touch_position(uint16_t *x, uint16_t *y){
    uint8_t data[4];
    Inf_CST816D_read_register(0x03, data, 4);
    *x = 240-(((data[0] & 0x0F) << 8) | data[1]);
    *y = ((data[2] & 0x0F) << 8) | data[3];
}

