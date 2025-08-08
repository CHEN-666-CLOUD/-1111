/**
 * @file    main.c
 * @brief   主程序模块，负责系统初始化和协调应用层
 * @author  CHEN-666-CLOUD
 * @date    2025-08-07
 */

#include "stm32h7xx_hal.h"
#include "waveform_generator.h"

/* Private function prototypes */
void SystemClock_Config(void);
void Error_Handler(void);

/**
 * @brief  主函数
 * @param  None
 * @retval int
 */
int main(void)
{
    /* 1. 复位所有外设，初始化Flash接口和Systick */
    HAL_Init();
    
    /* 2. 配置系统时钟 - 设置为最大频率480MHz以满足高性能需求 */
    SystemClock_Config();
    
    /* 3. 初始化波形生成器 */
    waveform_generator_init();
    
    /* 4. 启动波形输出 */
    waveform_generator_start();
    
    /* 5. 无限循环 */
    while (1)
    {
        /* CPU空闲，所有工作由DMA和外设在后台完成 */
    }
}

/**
 * @brief  系统时钟配置
 * @note   配置为STM32H743的最大频率480MHz
 * @param  None
 * @retval None
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
    
    /** 电源配置 */
    HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);
    
    /** 配置主内部稳压器输出电压 */
    /* 修正电压缩放级别，使用PWR_REGULATOR_VOLTAGE_SCALE1代替SCALE0 */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    
    while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
    
    /** 配置主PLL */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 5;     /* 假设HSE为25MHz，25/5=5MHz */
    RCC_OscInitStruct.PLL.PLLN = 192;   /* 5*192=960MHz VCO频率 */
    RCC_OscInitStruct.PLL.PLLP = 2;     /* 960/2=480MHz SYSCLK */
    RCC_OscInitStruct.PLL.PLLQ = 4;     /* 960/4=240MHz */
    RCC_OscInitStruct.PLL.PLLR = 2;     /* 960/2=480MHz */
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
    RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
    RCC_OscInitStruct.PLL.PLLFRACN = 0;
    
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    
    /** 初始化CPU, AHB, APB总线时钟 */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                                |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;    /* SYSCLK = 480MHz */
    RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;      /* HCLK = 240MHz */
    RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;     /* APB3 = 120MHz */
    RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;     /* APB1 = 120MHz */
    RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;     /* APB2 = 120MHz */
    RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;     /* APB4 = 120MHz */
    
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
    {
        Error_Handler();
    }
    
    /* 配置外设时钟源 */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_ADC;
    PeriphClkInitStruct.AdcClockSelection = RCC_ADCCLKSOURCE_CLKP;
    
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
 * @brief  错误处理函数
 * @param  None
 * @retval None
 */
void Error_Handler(void)
{
    /* 错误处理，例如点亮错误指示灯或输出调试信息 */
    __disable_irq();
    while (1)
    {
    }
}

#ifdef  USE_FULL_ASSERT
/**
 * @brief  断言失败回调函数
 * @param  file: 源文件名
 * @param  line: 失败的代码行号
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* 用户可以添加自己的实现来报告文件名和行号 */
}
#endif /* USE_FULL_ASSERT */
