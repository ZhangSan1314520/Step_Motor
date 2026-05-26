
#include "FreeRTOS.h"
#include "task.h"
#include "ex_math.hpp"
#include "HAL_System.hpp"
#include "MC_Serial.hpp"
#include "bsp.hpp"
#include "Step.hpp"

void Task_SystemInit(void *argument)
{
    HAL_System::init(); //初始化滴答计时器
    HAL_System::DWT_Init(); //初始化DWT，用于微秒级别的高精度计时
    cordic_init(); //初始化CORDIC库，用于计算三角函数
    MC_Serial::init(); //初始化串口 
    Motor_M1.Motor_Init(); //初始化步进电机M1
    
    vTaskDelete(NULL); //删除任务
}



