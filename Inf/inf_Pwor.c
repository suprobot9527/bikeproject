#include "inf_Pwor.h"

typedef enum
{
    // 上电后等待按键稳定松开，跳过开机过程的按键动作。
    INF_PWR_WAIT_BOOT_RELEASE = 0,
    // 等待一次稳定按下。
    INF_PWR_WAIT_PRESS,
    // 已按下，等待稳定松开并触发电源动作。
    INF_PWR_WAIT_RELEASE
} inf_pwr_key_state_t;

// 按键按下后的拉低电源控制引脚
static bool inf_Pwor_LowPowerControl(void)
{
    static inf_pwr_key_state_t key_state = INF_PWR_WAIT_BOOT_RELEASE;
    GPIO_PinState key_pin = HAL_GPIO_ReadPin(PWR_KEY_DET_GPIO_Port, PWR_KEY_DET_Pin);

    // 上电后先等一次稳定松开，避免把开机过程当成关机动作
    if (key_state == INF_PWR_WAIT_BOOT_RELEASE)
    {
        if (key_pin == GPIO_PIN_SET)
        {
            vTaskDelay(10);
            if (HAL_GPIO_ReadPin(PWR_KEY_DET_GPIO_Port, PWR_KEY_DET_Pin) == GPIO_PIN_SET)
            {
                key_state = INF_PWR_WAIT_PRESS;
            }
        }
        return false;
    }

    // 等待稳定按下
    if (key_state == INF_PWR_WAIT_PRESS)
    {
        if (key_pin == GPIO_PIN_RESET)
        {
            vTaskDelay(10);
            if (HAL_GPIO_ReadPin(PWR_KEY_DET_GPIO_Port, PWR_KEY_DET_Pin) == GPIO_PIN_RESET)
            {
                key_state = INF_PWR_WAIT_RELEASE;
            }
        }
        return false;
    }

    // 按下后等待稳定松开，松开后触发一次电源动作
    if (key_state == INF_PWR_WAIT_RELEASE)
    {
        if (key_pin == GPIO_PIN_SET)
        {
            vTaskDelay(10);
            if (HAL_GPIO_ReadPin(PWR_KEY_DET_GPIO_Port, PWR_KEY_DET_Pin) == GPIO_PIN_SET)
            {
                key_state = INF_PWR_WAIT_PRESS;
                return true;
            }
        }
    }

    return false;
}
// 关机
void inf_Pwor_Shutdown(void)
{
    if (inf_Pwor_LowPowerControl())
    {
        GPIO_PinState pwr_en_state = HAL_GPIO_ReadPin(PWR_EN_GPIO_Port, PWR_EN_Pin);

        // 统一用一次按键事件翻转电源保持脚，支持关机后再次开机。
        if (pwr_en_state == GPIO_PIN_SET)
        {
            // 当前为上电，执行关机
            HAL_GPIO_WritePin(PWR_EN_GPIO_Port, PWR_EN_Pin, GPIO_PIN_RESET);
        }
        else
        {
            // 当前为关机态，允许按键再次开机
            HAL_GPIO_WritePin(PWR_EN_GPIO_Port, PWR_EN_Pin, GPIO_PIN_SET);
        }
    }
}

// adc初始化
void inf_Pwor_ADCinit(void)
{
    // 启动adc
    HAL_ADC_Start(&hadc1);
}

// 获取电压
float inf_Pwor_GetVoltage(void)
{
    // 读取adc值
   return (3.3f * HAL_ADC_GetValue(&hadc1) / 4096) * 2;
}

// 检测当前是否正在充电
bool inf_Pwor_IsCharging(void)
{
    // 充电时为低电平
    return HAL_GPIO_ReadPin(BAT_CHG_DET_GPIO_Port, BAT_CHG_DET_Pin) == GPIO_PIN_RESET;
}
