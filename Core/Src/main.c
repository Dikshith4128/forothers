#include "main.h"
#include "system_init.h"

#include "sdk_common.h"
#include "sdk_usart.h"
#include "sdk_usart_dma.h"
#include "usart.h"


uint8_t u1 = 'A';
uint8_t *ud1 = &u1;

uint8_t u2 = 'B';
uint8_t *ud2 = &u2;

uint8_t u3 = 'C';
uint8_t *ud3 = &u3;

uint8_t u4 = 'D';
uint8_t *ud4 = &u4;

uint8_t test1[] = "\n\rUSART1\n\r";
uint8_t test2[] = "\n\rUSART2\n\r";
uint8_t test3[] = "\n\rUSART3\n\r";
uint8_t test4[] = "\n\rUSART4\n\r";

int main(void)
{
    system_init();        // System clock and basic setup
    gpio_test_init();     // Configure LED pin (PA5)
                
    usart_pc_poll_init();
    usart_pc_int_init();
/*
    usart_printer_poll_init();
    usart_printer_int_init();

    usart_pc_app_poll_init();
    usart_pc_app_int_init();


    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);
    uint8_t tx_buf[] = "HELLO DMA\r\n";
    uint8_t tx_buf1[sizeof(tx_buf)-1] = {0} ;
    usart1_dma_send(tx_buf, sizeof(tx_buf) - 1);

    usart1_dma_rec(tx_buf1,sizeof(tx_buf) - 1 );
    LL_mDelay(3000);
    usart1_dma_send(tx_buf1, sizeof(tx_buf1) - 1);
*/
 

    //sdk_usart1_init();    // Initialize USART1
   // sdk_usart2_init();    // Initialize USART2  rx on dev board connected to STLK pins on devboards
   // sdk_usart3_init();    // Initialize USART3
   // sdk_usart4_init();    // Initialize USART4
   // sdk_usart5_init();    // Initialize USART5
   // sdk_usart6_init();    // Initialize USART5

    while (1)
    {
#if 0 
        if(LL_USART_IsEnabled(USART1))
        {
            LL_mDelay(500);
            sdk_usart_send_char(USART1,ud1); 
            sdk_usart_send_string(USART1,test1);
        }

        if(LL_USART_IsEnabled(USART2))
        {
            LL_mDelay(500);
            sdk_usart_send_char(USART2,ud2); 
            sdk_usart_send_string(USART2,test2);
        }

        if(LL_USART_IsEnabled(USART3))
        {
            LL_mDelay(500);
            sdk_usart_send_char(USART3,ud3); 
            sdk_usart_send_string(USART3,test3);
        }

        if(LL_USART_IsEnabled(USART4))
        {
            LL_mDelay(500);
            sdk_usart_send_char(USART4,ud4); 
            sdk_usart_send_string(USART4,test4);
        }
#endif 
    }
}
void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    
    }


}

