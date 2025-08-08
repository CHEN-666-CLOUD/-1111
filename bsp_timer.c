/**
 * @file    bsp_timer.c
 * @brief   定时器驱动模块实现，用于精确触发DAC采样
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#include "bsp_timer.h"

/* 前向声明 */
void Error_Handler(void);

/* 定时器句柄 */
static TIM_HandleTypeDef htim6;

/**
 * @brief  初始化TIM6定时器
 * @param  trigger_frequency: 触发频率(Hz)
 * @retval None
 */
void bsp_timer_init(uint32_t trigger_frequency)
{
    uint32_t tim_clk;
    uint32_t prescaler;
    uint32_t period;
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    uint32_t actual_freq;
    
    /* 获取定时器时钟频率 - 由于STM32H7的特性，若APB1分频不为1，则定时器时钟为2*APB1时钟 */
    tim_clk = HAL_RCC_GetPCLK1Freq() * 2; /* APB1时钟在SystemClock_Config中配置为240MHz */
    
    /* 计算最佳分频值和周期值，以获得精确的频率 */
    /* 优先考虑较小的分频值，以减少抖动 */
    prescaler = 0; /* 从0开始意味着分频系数为1 */
    
    /* 计算重装载值 */
    period = tim_clk / ((prescaler + 1) * trigger_frequency);
    
    /* 如果计算的周期值过大，增加分频值 */
    while (period > 65535 && prescaler < 65535) {
        prescaler++;
        period = tim_clk / ((prescaler + 1) * trigger_frequency);
    }
    
    /* 确保不超出定时器范围 */
    if (period > 65535) {
        /* 如果发生这种情况，需要增加分频值或降低采样率 */
        period = 65535;
    }
    
    /* 配置定时器 */
    htim6.Instance = TIM6;
    htim6.Init.Prescaler = prescaler;
    htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim6.Init.Period = period - 1; /* 重装载值从0开始计数，所以减1 */
    htim6.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    
    /* 初始化TIM6 */
    if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
    {
        /* 初始化错误处理 */
        Error_Handler();
    }
    
    /* 配置TIM6触发输出(TRGO)信号 */
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE; /* 更新事件作为触发源 */
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    
    if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
    {
        /* 配置错误处理 */
        Error_Handler();
    }
    
    /* 计算实际触发频率，用于调试 */
    actual_freq = tim_clk / ((prescaler + 1) * period);
    (void)actual_freq; /* 避免编译警告 */
}

/**
 * @brief  启动定时器
 * @param  None
 * @retval None
 */
void bsp_timer_start(void)
{
    /* 启动基本定时器，开始产生触发信号 */
    HAL_TIM_Base_Start(&htim6);
}

/**
 * @brief  定时器MSP初始化回调 - 会被HAL库自动调用
 * @param  htim: 定时器句柄
 * @retval None
 */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* htim)
{
    if (htim->Instance == TIM6)
    {
        /* 使能TIM6时钟 */
        __HAL_RCC_TIM6_CLK_ENABLE();
    }
}
