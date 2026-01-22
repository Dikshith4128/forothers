#include "usart.h"
#include "sdk_usart.h"
#include "bsp_usart.h"



sdk_usart_handle_t usart_pc_handle;
LL_USART_InitTypeDef usart_pc_config;

volatile bool usart_pc_tx_on_going = false;
volatile bool usart_pc_rx_on_going = false;
volatile bool usart_pc_rx_error    = false;

sdk_usart_handle_t usart_printer_handle;
LL_USART_InitTypeDef usart_printer_config;

volatile bool usart_printer_tx_on_going = false;
volatile bool usart_printer_rx_on_going = false;
volatile bool usart_printer_rx_error    = false;

sdk_usart_handle_t usart_pc_app_handle;
LL_USART_InitTypeDef usart_pc_app_config;

volatile bool usart_pc_app_tx_on_going = false;
volatile bool usart_pc_app_rx_on_going = false;
volatile bool usart_pc_app_rx_error    = false;

void sdk_usart_pc_transfer_callback(sdk_usart_handle_t *handle, sdk_status_t status, void *userData)
{
       if (SDK_STATUS_USART_TX_IDLE == status) {
           usart_pc_tx_on_going = false;
       }

       if (SDK_STATUS_USART_RX_IDLE == status) {
           usart_pc_rx_on_going = false;
       }

       if (SDK_STATUS_USART_RX_ERROR == status) {
           usart_pc_rx_error = false;
       }

}

uint8_t data[25] = "srt_blocking_write\n\r"; 

uint8_t recv[50]; 

uint8_t c = 'A';

void usart_pc_poll_init(void)
{
    if(SDK_STATUS_INVALID_ARGUMENT == sdk_usart_create_handle(BSP_USART_PC_INSTANCE, &usart_pc_handle, &usart_pc_config)) {

    }

    sdk_usart_init(&usart_pc_handle, BSP_USART_PC_CLK);
    sdk_usart_poll_write_single_blocking(&usart_pc_handle,c);
#if 0


    sdk_usart_poll_read_blocking(&usart_pc_handle, recv, 20);
    sdk_usart_poll_write_str_blocking(&usart_pc_handle,(uint8_t *)recv);

    sdk_usart_poll_write_blocking(&usart_pc_handle,(uint8_t *)"write_blocking\n\r",18);
    sdk_usart_poll_write_str_blocking(&usart_pc_handle,(uint8_t *)data);
#endif

}

#define USART_PC_INT_RB_SIZE 2
static uint8_t usart_pc_int_rbuffer[USART_PC_INT_RB_SIZE];


void usart_pc_int_init(void)
{
#if 1
    
    uint8_t hello_xfer[22] = "non_blocking_USART1\n\r";
    sdk_usart_transfer_t xfer;

    xfer.data = hello_xfer;
    xfer.data_size = strlen((char *)hello_xfer);


    sdk_usart_init_it_handle(&usart_pc_handle, BSP_USART_PC_IRQn, BSP_USART_PC_IRQn_PRIO, sdk_usart_pc_transfer_callback, NULL);
    sdk_usart_start_read_ring_buffer(&usart_pc_handle, usart_pc_int_rbuffer, USART_PC_INT_RB_SIZE);

 //   usart_pc_tx_on_going = true;
   // sdk_usart_write_non_blocking(&usart_pc_handle,&xfer);

    // while(usart_pc_tx_on_going == true){};
      //  LL_mDelay(2);
#endif
}

void sdk_usart_printer_transfer_callback(sdk_usart_handle_t *handle, sdk_status_t status, void *userData)
{
       if (SDK_STATUS_USART_TX_IDLE == status) {
           usart_printer_tx_on_going = false;
       }

       if (SDK_STATUS_USART_RX_IDLE == status) {
           usart_printer_rx_on_going = false;
       }

       if (SDK_STATUS_USART_RX_ERROR == status) {
           usart_printer_rx_error = false;
       }

}

void usart_printer_poll_init(void)
{
    if(SDK_STATUS_INVALID_ARGUMENT == sdk_usart_create_handle(BSP_USART_PRINTER_INSTANCE, &usart_printer_handle, &usart_printer_config)) {

    }

    sdk_usart_init(&usart_printer_handle, BSP_USART_PRINTER_CLK);

#if 0

    sdk_usart_poll_write_single_blocking(&usart_printer_handle,c);

    sdk_usart_poll_read_blocking(&usart_printer_handle, recv, 20);
    sdk_usart_poll_write_str_blocking(&usart_printer_handle,(uint8_t *)recv);

    sdk_usart_poll_write_blocking(&usart_printer_handle,(uint8_t *)"write_blocking\n\r",18);
    sdk_usart_poll_write_str_blocking(&usart_printer_handle,(uint8_t *)data);
#endif

}

#define USART_PRINTER_INT_RB_SIZE 2
static uint8_t usart_printer_int_rbuffer[USART_PRINTER_INT_RB_SIZE];

void usart_printer_int_init(void)
{
#if 1

    uint8_t usart3_test[22] = "non_blocking_USART3\n\r";
    sdk_usart_transfer_t xfer;

    xfer.data = usart3_test;
    xfer.data_size = strlen((char *)usart3_test);


    sdk_usart_init_it_handle(&usart_printer_handle, BSP_USART_PRINTER_IRQn, BSP_USART_PRINTER_IRQn_PRIO, sdk_usart_printer_transfer_callback, NULL);
    sdk_usart_start_read_ring_buffer(&usart_printer_handle, usart_printer_int_rbuffer, USART_PRINTER_INT_RB_SIZE);

    usart_printer_tx_on_going = true;
    sdk_usart_write_non_blocking(&usart_printer_handle,&xfer);

    while(usart_printer_tx_on_going == true){};
        LL_mDelay(2);

#endif
}


void sdk_usart_pc_app_transfer_callback(sdk_usart_handle_t *handle, sdk_status_t status, void *userData)
{
       if (SDK_STATUS_USART_TX_IDLE == status) {
           usart_pc_app_tx_on_going = false;
       }

       if (SDK_STATUS_USART_RX_IDLE == status) {
           usart_pc_app_rx_on_going = false;
       }

       if (SDK_STATUS_USART_RX_ERROR == status) {
           usart_pc_app_rx_error = false;
       }

}

void usart_pc_app_poll_init(void)
{
    if(SDK_STATUS_INVALID_ARGUMENT == sdk_usart_create_handle(BSP_USART_PC_APP_INSTANCE, &usart_pc_app_handle, &usart_pc_app_config)) {

    }

    sdk_usart_init(&usart_pc_app_handle, BSP_USART_PC_APP_CLK);

#if 1

    sdk_usart_poll_write_single_blocking(&usart_pc_app_handle,c);

    sdk_usart_poll_read_blocking(&usart_pc_app_handle, recv, 20);
    sdk_usart_poll_write_str_blocking(&usart_pc_app_handle,(uint8_t *)recv);

    sdk_usart_poll_write_blocking(&usart_pc_app_handle,(uint8_t *)"write_blocking\n\r",18);
    sdk_usart_poll_write_str_blocking(&usart_pc_app_handle,(uint8_t *)data);
#endif

}

#define USART_PC_APP_INT_RB_SIZE 2
static uint8_t usart_pc_app_int_rbuffer[USART_PC_APP_INT_RB_SIZE];

void usart_pc_app_int_init(void)
{
#if 1

    uint8_t usart4_test[22] = "non_blocking_USART4\n\r";
    sdk_usart_transfer_t xfer;

    xfer.data = usart4_test;
    xfer.data_size = strlen((char *)usart4_test);


    sdk_usart_init_it_handle(&usart_pc_app_handle, BSP_USART_PC_APP_IRQn, BSP_USART_PC_APP_IRQn_PRIO, sdk_usart_pc_app_transfer_callback, NULL);
    sdk_usart_start_read_ring_buffer(&usart_pc_app_handle, usart_pc_app_int_rbuffer, USART_PC_APP_INT_RB_SIZE);

    usart_pc_app_tx_on_going = true;
    sdk_usart_write_non_blocking(&usart_pc_app_handle,&xfer);

    while(usart_pc_app_tx_on_going == true){};
        LL_mDelay(2);


#endif
}
