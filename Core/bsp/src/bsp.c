#include "bsp.h"
#include "bsp_usart.h"

void bsp_init()
{

/*
    bsp_usart1_gpio_init();
    bsp_usart2_gpio_init();
    bsp_usart3_gpio_init();
    bsp_usart4_gpio_init();
    bsp_usart5_gpio_init();
    bsp_usart6_gpio_init();
*/
    bsp_usart_pc_gpio_init();
    bsp_usart_printer_gpio_init();
    bsp_usart_pc_app_gpio_init();
}
