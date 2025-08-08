/**
 * @file    bsp_timer.h
 * @brief   定时器驱动模块，负责精确触发DAC采样
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#ifndef BSP_TIMER_H
#define BSP_TIMER_H

#include "stm32h7xx_hal.h"

/**
 * @brief  初始化定时器作为DAC触发源
 * @param  trigger_frequency: 触发频率(Hz)，即DAC的采样率
 * @note   自动根据APB1时钟频率计算最佳的预分频和周期值
 * @retval None
 */
void bsp_timer_init(uint32_t trigger_frequency);

/**
 * @brief  启动定时器，开始产生触发信号
 * @param  None
 * @retval None
 */
void bsp_timer_start(void);

#endif /* BSP_TIMER_H */
