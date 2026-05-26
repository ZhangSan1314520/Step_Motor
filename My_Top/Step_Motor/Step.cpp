#include "Step.hpp"

Step_Motor Motor_M1(M1_STEP_htim, M1_STEP_CHANNEL, M1_DIR_PORT, M1_DIR_PIN, M1_EN_PORT, M1_EN_PIN);
Step_Motor Motor_M2(M2_STEP_htim, M2_STEP_CHANNEL, M2_DIR_PORT, M2_DIR_PIN, M2_EN_PORT, M2_EN_PIN);


void Step_Motor::Set_Motor_DTR(bool dtr) //0:向下正转 1:向上反转
{
    HAL_TIM_PWM_Stop(htim_, channel_);       // 停PWM
    HAL_GPIO_WritePin(DIR_PORT_, DIR_PIN_, dtr ? GPIO_PIN_SET : GPIO_PIN_RESET);//拉低正转摄像头向下运动
    for(int i=0;i<20;i++){} //短暂延时，确保方向信号稳定
     HAL_TIM_PWM_Start(htim_, channel_);      // 重开PWM
}


void Step_Motor::Set_Motor_EN(bool en) // 1:使能电机 0:关闭电机
{
    HAL_TIM_PWM_Start(htim_, channel_);
    HAL_GPIO_WritePin(EN_PORT_, EN_PIN_, en ? GPIO_PIN_RESET : GPIO_PIN_SET);//拉低使能
    vTaskDelay(pdMS_TO_TICKS(1));
}

void Step_Motor::Set_Motor_Frequency(uint16_t Fre) //设置电机频率
{
    uint32_t arr = (STM32_Clock/Fre); // 
    if (arr > 65535) {
        return;
    }
    __HAL_TIM_SET_AUTORELOAD(htim_, arr-1);
    __HAL_TIM_SET_COMPARE(htim_, channel_, arr/2);//设置0.5占空比
}

void Step_Motor::Set_Motor_DutyCycle(float DutyCycle)   //设置占空比
{
    uint32_t Motor_ARR,CCR_VAL = 0;
    Set_Motor_EN(true);//使能电机
    if(DutyCycle>1.0f || DutyCycle<0.0f) DutyCycle = 0.5f; 
    Motor_ARR = __HAL_TIM_GET_AUTORELOAD(htim_);
    CCR_VAL = (uint32_t)(Motor_ARR*DutyCycle);
    __HAL_TIM_SET_COMPARE(htim_, channel_, CCR_VAL);
}



// ── M1 的独立定时器周期结束回调 ──
static void M1_Tim_Callback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == M1_STEP_TIM) // 判断是否是当前定时器中断
    {
        Motor_M1.Step_Handler();
    }
}

// ── M2 的独立定时器周期结束回调 ──
static void M2_Tim_Callback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == M2_STEP_TIM) // 判断是否是当前定时器中断
    {
        Motor_M2.Step_Handler();
    }
}
void Step_Motor::Motor_Init()
{
    Set_Motor_Frequency(motor_frequency); //默认100Hz频率
    Set_Motor_DTR(motor_direction);
    Set_Motor_DutyCycle(motor_duty_cycle);
    HAL_TIM_Base_Start_IT(htim_); //启动定时器周期中断 
    // 根据实例绑定不同的定时器周期结束回调 
    if (this == &Motor_M1)
        htim_->PeriodElapsedCallback = M1_Tim_Callback;
    else if (this == &Motor_M2)
        htim_->PeriodElapsedCallback = M2_Tim_Callback;
}


void Step_Motor::Step_Handler(void)
{
    motor_step_cnt++;                     // 每来一次中断 = 走了一步，步数+1

    switch (step_mode)
    {
        case 0:                           // 模式0：2400步反转一次
            if (motor_step_cnt >= 2300) { //极限2300
                motor_step_cnt = 0;       // 清零步数，重新计数
                motor_direction = !motor_direction;   // 反转方向
                Set_Motor_DTR(motor_direction);       // 写DIR引脚（内部会停PWM→设DIR→重开PWM）
            }
            break;

        case 1: 
            break;
        default:
            break;
    }
}
