/**
 * @file    bsp_dac_dma.h
 * @brief   DAC和DMA驱动模块，实现高精度模拟信号输出
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#ifndef BSP_DAC_DMA_H
#define BSP_DAC_DMA_H

#include "stm32h7xx_hal.h"

/**
 * @brief  初始化DAC和DMA配置
 * @note   配置DAC1通道1(PA4)和对应的DMA通道
 * @param  None
 * @retval None
 */
void bsp_dac_dma_init(void);

/**
 * @brief  启动DAC的DMA传输
 * @param  pData: 指向波形数据缓冲区的指针
 * @param  length: 波形数据点数
 * @note   DMA配置为循环模式，确保连续输出波形
 * @retval None
 */
void bsp_dac_dma_start(const uint16_t* pData, uint32_t length);

#endif /* BSP_DAC_DMA_H */
