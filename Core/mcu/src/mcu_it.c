#include "mcu_it.h"
#include "sdk_usart.h"


extern sdk_usart_handle_t usart_pc_handle;
void BSP_USART_PC_IRQHandler(void)
{
//    usart1_dma_send((uint8_t *)"dma_usatr1\n\r", 14);
//    sdk_usart_handle_irq(&usart_pc_handle);
    LL_GPIO_SetOutputPin(GPIOA, LL_GPIO_PIN_5);
}

extern sdk_usart_handle_t usart_printer_handle;
extern sdk_usart_handle_t usart_pc_app_handle;
void BSP_USART_PRINTER_IRQHandler(void)   // same for PC_APP
{
    if(LL_USART_IsActiveFlag_RXNE(USART3) || LL_USART_IsActiveFlag_TXE(USART3)){
        sdk_usart_handle_irq(&usart_printer_handle);
      }

    if(LL_USART_IsActiveFlag_RXNE(USART4) ||LL_USART_IsActiveFlag_TXE(USART4)){
        sdk_usart_handle_irq(&usart_pc_app_handle);
    }
}
