/**
 * @file    waveform_generator.h
 * @brief   波形生成器应用层模块，协调硬件资源生成所需波形
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#ifndef WAVEFORM_GENERATOR_H
#define WAVEFORM_GENERATOR_H

#include "stm32h7xx_hal.h"

/**
 * @brief  初始化波形生成器
 * @note   计算波形数据并初始化底层硬件
 * @param  None
 * @retval None
 */
void waveform_generator_init(void);

/**
 * @brief  启动波形输出
 * @note   开始DMA传输和定时器触发
 * @param  None
 * @retval None
 */
void waveform_generator_start(void);

#endif /* WAVEFORM_GENERATOR_H */
