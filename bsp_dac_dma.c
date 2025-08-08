/**
 * @file    bsp_dac_dma.c
 * @brief   DAC和DMA驱动模块实现，负责高精度模拟信号输出
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#include "bsp_dac_dma.h"

/* 前向声明 */
void Error_Handler(void);

/* DAC句柄 */
static DAC_HandleTypeDef hdac1;
/* DMA句柄 */
static DMA_HandleTypeDef hdma_dac1;

/**
 * @brief  初始化DAC和DMA
 * @param  None
 * @retval None
 */
void bsp_dac_dma_init(void)
{
    /* DAC通道配置 */
    DAC_ChannelConfTypeDef sConfig = {0};
    
    /* DAC基本初始化 */
    hdac1.Instance = DAC1;
    if (HAL_DAC_Init(&hdac1) != HAL_OK)
    {
        Error_Handler();
    }
    
    /* DAC通道1配置 */
    sConfig.DAC_SampleAndHold = DAC_SAMPLEANDHOLD_DISABLE;
    sConfig.DAC_Trigger = DAC_TRIGGER_T6_TRGO; /* 使用TIM6的TRGO信号触发DAC */
    sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE; /* 关键配置: 启用输出缓冲以防止负载导致的失真 */
    sConfig.DAC_ConnectOnChipPeripheral = DAC_CHIPCONNECT_DISABLE;
    sConfig.DAC_UserTrimming = DAC_TRIMMING_FACTORY;
    
    if (HAL_DAC_ConfigChannel(&hdac1, &sConfig, DAC_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * @brief  启动DAC的DMA传输
 * @param  pData: 波形数据数组指针
 * @param  length: 数组长度
 * @retval None
 */
void bsp_dac_dma_start(const uint16_t* pData, uint32_t length)
{
    /* 启动DAC的DMA传输，使用循环模式 */
    if (HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1, (uint32_t*)pData, length, DAC_ALIGN_12B_R) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * @brief  DAC MSP初始化回调 - 会被HAL库自动调用
 * @param  hdac: DAC句柄指针
 * @retval None
 */
void HAL_DAC_MspInit(DAC_HandleTypeDef* hdac)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    if(hdac->Instance == DAC1)
    {
        /* DAC时钟使能 */
        __HAL_RCC_DAC12_CLK_ENABLE();
        /* GPIO时钟使能 */
        __HAL_RCC_GPIOA_CLK_ENABLE();
        
        /* 配置DAC GPIO: PA4 -> DAC1_OUT1 */
        GPIO_InitStruct.Pin = GPIO_PIN_4;
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        
        /* DMA控制器时钟使能 */
        __HAL_RCC_DMA1_CLK_ENABLE();
        
        /* 配置DMA - STM32H7使用BDMA而不是传统DMA */
        hdma_dac1.Instance = DMA1_Stream0;
        hdma_dac1.Init.Request = DMA_REQUEST_DAC1;
        hdma_dac1.Init.Direction = DMA_MEMORY_TO_PERIPH;
        hdma_dac1.Init.PeriphInc = DMA_PINC_DISABLE;
        hdma_dac1.Init.MemInc = DMA_MINC_ENABLE;
        hdma_dac1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
        hdma_dac1.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
        hdma_dac1.Init.Mode = DMA_CIRCULAR; /* 关键配置: 循环模式确保连续输出 */
        hdma_dac1.Init.Priority = DMA_PRIORITY_HIGH;
        hdma_dac1.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
        hdma_dac1.Init.MemBurst = DMA_MBURST_SINGLE;
        hdma_dac1.Init.PeriphBurst = DMA_PBURST_SINGLE;
        
        if (HAL_DMA_Init(&hdma_dac1) != HAL_OK)
        {
            Error_Handler();
        }
        
        /* 关联DMA句柄和DAC句柄 */
        __HAL_LINKDMA(hdac, DMA_Handle1, hdma_dac1);
        
        /* 配置DMA中断优先级 - 设置为高优先级以确保传输不被打断 */
        HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
    }
}

/**
 * @brief DMA1_Stream0中断处理函数
 */
void DMA1_Stream0_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_dac1);
}
