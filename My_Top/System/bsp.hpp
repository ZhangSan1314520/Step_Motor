// #include "bsp.hpp"


#pragma once

#include "usart.h"
#include "tim.h"
#include "gpio.h"


#define STM32_Clock 100000
#define M1_STEP_htim  &htim3  //M1电机 脉冲信号PWM定时器
#define M1_STEP_TIM  TIM3  //M1电机 脉冲信号PWM定时器
#define M1_STEP_CHANNEL  TIM_CHANNEL_1   //M1电机 脉冲信号PWM定时器通道
#define M2_STEP_htim  &htim2  //M2电机 脉冲信号PWM定时器
#define M2_STEP_TIM  TIM2  //M2电机 脉冲信号PWM定时器
#define M2_STEP_CHANNEL  TIM_CHANNEL_1   //M2电机 脉冲信号PWM定时器通道

#define System_htim &htim5    //计时定时器


#define Vofa_huart &huart4    //Vofa串口
#define CLI_huart &huart1     //CLI串口和打印输出

// ==================== 电机1 ====================
#define M1_DIR_PORT     M1_DIR_GPIO_Port //电机方向脚
#define M1_DIR_PIN      M1_DIR_Pin       

#define M1_EN_PORT      M1_EN_GPIO_Port  //电机使能脚
#define M1_EN_PIN       M1_EN_Pin

#define M1_MS1_PORT     M1_MS1_GPIO_Port //电机微步选择1 
#define M1_MS1_PIN      M1_MS1_Pin

#define M1_MS2_PORT     M1_MS2_GPIO_Port //电机微步选择2
#define M1_MS2_PIN      M1_MS2_Pin

// ==================== 电机2 ====================
#define M2_DIR_PORT     M2_DIR_GPIO_Port
#define M2_DIR_PIN      M2_DIR_Pin

#define M2_EN_PORT      M2_EN_GPIO_Port
#define M2_EN_PIN       M2_EN_Pin

#define M2_MS1_PORT     M2_MS1_GPIO_Port
#define M2_MS1_PIN      M2_MS1_Pin

#define M2_MS2_PORT     M2_MS2_GPIO_Port
#define M2_MS2_PIN      M2_MS2_Pin

