/**
 * @file    waveform_generator.c
 * @brief   波形生成器应用层模块实现，协调硬件资源生成高保真波形
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#include "waveform_generator.h"
#include "bsp_timer.h"
#include "bsp_dac_dma.h"
#include <math.h>

/* 前向声明 */
void Error_Handler(void);

/* 波形参数定义 */
#define SINE_FREQ           100000      /* 正弦波频率100kHz */
#define POINTS_PER_CYCLE    32          /* 每个周期的采样点数 */
#define NUM_CYCLES          10          /* 一个信号包中的周期数 */
#define TOTAL_POINTS        (POINTS_PER_CYCLE * NUM_CYCLES) /* 总采样点数 = 320 */
#define DAC_MAX_VALUE       4095        /* DAC 12位分辨率最大值 */
#define SAMPLE_RATE         (SINE_FREQ * POINTS_PER_CYCLE) /* 采样率 = 3.2 Msps */

/* 波形数据缓冲区 */
static uint16_t waveform_buffer[TOTAL_POINTS];

/**
 * @brief  计算波形数据
 * @note   生成正弦波并应用汉宁窗调制，映射到DAC范围
 * @param  None
 * @retval None
 */
static void calculate_waveform_data(void)
{
    float sine_value, hanning_value;
    float pi = 3.14159265358979f;
    float amplitude = DAC_MAX_VALUE / 2.0f; /* 将振幅设置为DAC范围的一半 */
    float offset = DAC_MAX_VALUE / 2.0f;    /* 偏移量使波形居中在DAC范围内 */
    float modulated_value;
    uint32_t i;
    
    /* 计算正弦波并应用汉宁窗 */
    for (i = 0; i < TOTAL_POINTS; i++)
    {
        /* 计算正弦波值，范围[-1, 1] */
        sine_value = sinf(2.0f * pi * (float)i / POINTS_PER_CYCLE);
        
        /* 计算汉宁窗值，范围[0, 1] */
        /* 汉宁窗公式: 0.5 * (1 - cos(2π*n/(N-1))) */
        hanning_value = 0.5f * (1.0f - cosf(2.0f * pi * i / (TOTAL_POINTS - 1)));
        
        /* 应用汉宁窗调制并映射到DAC范围[0, 4095] */
        modulated_value = sine_value * hanning_value;
        waveform_buffer[i] = (uint16_t)(modulated_value * amplitude + offset);
    }
}

/**
 * @brief  初始化波形生成器
 * @param  None
 * @retval None
 */
void waveform_generator_init(void)
{
    /* 1. 计算波形数据 */
    calculate_waveform_data();
    
    /* 2. 初始化底层硬件 */
    /* 初始化定时器，设定触发频率为采样率 */
    bsp_timer_init(SAMPLE_RATE);
    
    /* 初始化DAC和DMA */
    bsp_dac_dma_init();
}

/**
 * @brief  启动波形输出
 * @param  None
 * @retval None
 */
void waveform_generator_start(void)
{
    /* 1. 启动DAC DMA传输 - 必须先启动DMA，确保DAC有数据可用 */
    bsp_dac_dma_start(waveform_buffer, TOTAL_POINTS);
    
    /* 2. 启动定时器 - 定时器触发DAC转换 */
    bsp_timer_start();
}
