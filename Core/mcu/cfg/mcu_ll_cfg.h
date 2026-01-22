#ifndef __MCU_LL_CONF_H__
#define __MCU_LL_CONF_H__

#define MCU_LL_MODULE_ENABLED
#define MCU_LL_ADC_MODULE_ENABLED
#define MCU_LL_COMP_MODULE_ENABLED
#define MCU_LL_CORTEX_MODULE_ENABLED
#define MCU_LL_CRC_MODULE_ENABLED
#define MCU_LL_CRS_MODULE_ENABLED
#define MCU_LL_DAC_MODULE_ENABLED
#define MCU_LL_DMA_MODULE_ENABLED
#define MCU_LL_DMAMUX_MODULEENABLED
#define MCU_LL_EXTI_MODULE_ENABLED
#define MCU_LL_GPIO_MODULE_ENABLED
#define MCU_LL_I2C_MODULE_ENABLED
#define MCU_LL_IWDG_MODULE_ENABLED
#define MCU_LL_LPTIM_MODULE_ENABLED
#define MCU_LL_LPUART_MODULE_ENABLED
#define MCU_LL_PWR_MODULE_ENABLED
#define MCU_LL_RCC_MODULE_ENABLED
#define MCU_LL_RNG_MODULE_ENABLED
#define MCU_LL_RTC_MODULE_ENABLED
#define MCU_LL_SPI_MODULE_ENABLED
#define MCU_LL_TIM_MODULE_ENABLED
#define MCU_LL_UCPD_MODULE_ENABLED
#define MCU_LL_USART_MODULE_ENABLED
#define MCU_LL_USB_MODULE_ENABLED
#define MCU_LL_WWDG_MODULE_ENABLED


#ifdef MCU_LL_MODULE_ENABLED
 #include "stm32g0xx_ll_utils.h"
 #include "stm32g0xx_ll_system.h"
 #include "stm32g0xx_ll_bus.h"
#endif /* MCU_LL_MODULE_ENABLED */

#ifdef MCU_LL_ADC_MODULE_ENABLED
 #include "stm32g0xx_ll_adc.h"
#endif /* MCU_LL_ADC_MODULE_ENABLED */

#ifdef MCU_LL_COMP_MODULE_ENABLED
 #include "stm32g0xx_ll_comp.h"
#endif /* MCU_LL_COMP_MODULE_ENABLED */

#ifdef MCU_LL_CORTEX_MODULE_ENABLED
 #include "stm32g0xx_ll_cortex.h"
#endif /* MCU_LL_CORTEX_MODULE_ENABLED */

#ifdef MCU_LL_CRC_MODULE_ENABLED
 #include "stm32g0xx_ll_crc.h"
#endif /* MCU_LL_CRC_MODULE_ENABLED */

#ifdef MCU_LL_CRS_MODULE_ENABLED
 #include "stm32g0xx_ll_crs.h"
#endif /* MCU_LL_CRS_MODULE_ENABLED */

#ifdef MCU_LL_DAC_MODULE_ENABLED
 #include "stm32g0xx_ll_dac.h"
#endif /* MCU_LL_DAC_MODULE_ENABLED */

#ifdef MCU_LL_DMA_MODULE_ENABLED
 #include "stm32g0xx_ll_dma.h"
#endif /* MCU_LL_DMA_MODULE_ENABLED */

#ifdef MCU_LL_DMAMUX_MODULE_ENABLED
 #include "stm32g0xx_ll_dmamux.h"
#endif /* MCU_LL_DMAMUX_MODULE_ENABLED */

#ifdef MCU_LL_EXTI_MODULE_ENABLED
 #include "stm32g0xx_ll_exti.h"
#endif /* MCU_LL_EXTI_MODULE_ENABLED */

#ifdef MCU_LL_GPIO_MODULE_ENABLED
 #include "stm32g0xx_ll_gpio.h"
#endif /* MCU_LL_GPIO_MODULE_ENABLED */

#ifdef MCU_LL_I2C_MODULE_ENABLED
 #include "stm32g0xx_ll_i2c.h"
#endif /* MCU_LL_I2C_MODULE_ENABLED */

#ifdef MCU_LL_IWDG_MODULE_ENABLED
 #include "stm32g0xx_ll_iwdg.h"
#endif /* MCU_LL_IWDG_MODULE_ENABLED */

#ifdef MCU_LL_LPTIM_MODULE_ENABLED
 #include "stm32g0xx_ll_lptim.h"
#endif /* MCU_LL_LPTIM_MODULE_ENABLED */

#ifdef MCU_LL_LPUART_MODULE_ENABLED
 #include "stm32g0xx_ll_lpuart.h"
#endif /* MCU_LL_LPUART_MODULE_ENABLED */

#ifdef MCU_LL_PWR_MODULE_ENABLED
 #include "stm32g0xx_ll_pwr.h"
#endif /* MCU_LL_PWR_MODULE_ENABLED */

#ifdef MCU_LL_RCC_MODULE_ENABLED
 #include "stm32g0xx_ll_rcc.h"
#endif /* MCU_LL_RCC_MODULE_ENABLED */

#ifdef MCU_LL_RNG_MODULE_ENABLED
 #include "stm32g0xx_ll_rng.h"
#endif /* MCU_LL_RNG_MODULE_ENABLED */

#ifdef MCU_LL_RTC_MODULE_ENABLED
 #include "stm32g0xx_ll_rtc.h"
#endif /* MCU_LL_RTC_MODULE_ENABLED */

#ifdef MCU_LL_SPI_MODULE_ENABLED
 #include "stm32g0xx_ll_spi.h"
#endif /* MCU_LL_SPI_MODULE_ENABLED */

#ifdef MCU_LL_TIM_MODULE_ENABLED
 #include "stm32g0xx_ll_tim.h"
#endif /* MCU_LL_TIM_MODULE_ENABLED */

#ifdef MCU_LL_UCPD_MODULE_ENABLED
 #include "stm32g0xx_ll_ucpd.h"
#endif /* MCU_LL_UCPD_MODULE_ENABLED */

#ifdef MCU_LL_USART_MODULE_ENABLED
 #include "stm32g0xx_ll_usart.h"
#endif /* MCU_LL_USART_MODULE_ENABLED */

#ifdef MCU_LL_USB_MODULE_ENABLED
 #include "stm32g0xx_ll_usb.h"
#endif /* MCU_LL_USB_MODULE_ENABLED */

#ifdef MCU_LL_WWDG_MODULE_ENABLED
 #include "stm32g0xx_ll_wwdg.h"
#endif /* MCU_LL_WWDG_MODULE_ENABLED */

#endif // __MCU_LL_CONF_H__
