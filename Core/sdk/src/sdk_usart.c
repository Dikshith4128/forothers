#include "mcu.h"
#include "sdk_usart.h"
#include "bsp_usart.h"
#include "stm32g0b1xx.h"



enum _usart_transfer_states
{
    SDK_USART_TX_IDLE,
    SDK_USART_TX_BUSY,
    SDK_USART_RX_IDLE,
    SDK_USART_RX_BUSY
};

/************************************************************
 * Prototypes
 * *********************************************************/


static sdk_status_t sdk_usart_get_default_config(sdk_usart_handle_t *handle);


/************************************************************
 * Functions
 * *********************************************************/


static sdk_status_t sdk_usart_get_default_config(sdk_usart_handle_t *handle)
{
   sdk_assert(!((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)));
   if((NULL == handle) || (NULL == handle->base) || (NULL == handle->config )){
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   memset(handle->config, 0, sizeof(*handle->config));

   handle->config->BaudRate = 115200;
   handle->config->DataWidth = LL_USART_DATAWIDTH_8B;
   handle->config->StopBits = LL_USART_STOPBITS_1;
   handle->config->Parity = LL_USART_PARITY_NONE;
   handle->config->TransferDirection = LL_USART_DIRECTION_TX_RX;
   handle->config->HardwareFlowControl = LL_USART_HWCONTROL_NONE;
   handle->config->OverSampling = LL_USART_OVERSAMPLING_16;

   return SDK_STATUS_SUCCESS;
}


sdk_status_t sdk_usart_create_handle(USART_TypeDef *base,
                                     sdk_usart_handle_t *handle,
                                     LL_USART_InitTypeDef *config
                                     )
{

   /* Check 'base' */
   sdk_assert(!((NULL == base) || (NULL == handle)));
   if ((NULL == base) || (NULL == handle)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   sdk_assert(IS_UART_INSTANCE(base));
   if (!IS_UART_INSTANCE(base)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }


   memset(handle, 0, sizeof(*handle));
   handle->base = base;
   if(config != NULL) {
       handle->config = config;
       sdk_usart_get_default_config(handle);
   }


   return SDK_STATUS_SUCCESS;
}

sdk_status_t sdk_usart_deinit(sdk_usart_handle_t *handle)
{
    /* check arguments */
    sdk_assert(!((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)));
    if ((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)) {
        return SDK_STATUS_INVALID_ARGUMENT;
    }   

    sdk_assert(IS_UART_INSTANCE(handle->base));
    if (!IS_UART_INSTANCE(handle->base)) {
        return SDK_STATUS_INVALID_ARGUMENT;
    }   

    while(LL_USART_IsEnabled(handle->base) && !LL_USART_IsActiveFlag_TC(handle->base));   

    /* Disable 'transmit' interrupts */
    LL_USART_DisableIT_TXE(handle->base);
    LL_USART_DisableIT_TC(handle->base);
    /* Disable 'receive ' interrupts */
    LL_USART_DisableIT_RXNE(handle->base);
    LL_USART_DisableIT_ERROR(handle->base);
    /* Disable peripheral. */
    LL_USART_Disable(handle->base);
    LL_USART_DeInit(handle->base);
    /* Disable peripheral IRQn */
    NVIC_DisableIRQ(handle->irqn);

    return SDK_STATUS_SUCCESS;
}


sdk_status_t sdk_usart_init(sdk_usart_handle_t *handle, uint32_t clock_source)
{


   /* check arguments */
   sdk_assert(!((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)));
   if ((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   sdk_assert(IS_UART_INSTANCE(handle->base));
   if (!IS_UART_INSTANCE(handle->base)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   sdk_usart_deinit(handle);


   if(handle->base == USART1) {

        LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_USART1);
		LL_RCC_SetUSARTClockSource(clock_source);
   }

   else if(handle->base == USART2) {

        LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);
		LL_RCC_SetUSARTClockSource(clock_source);
   }

   else if(handle->base == USART3) {

        LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART3);
        LL_RCC_SetUSARTClockSource(LL_RCC_USART3_CLKSOURCE_PCLK1);
   }

   else if(handle->base == USART4) {

        LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART4);
   }

    LL_USART_Init(handle->base, handle->config);

    LL_USART_DisableIT_CTS(handle->base);
    LL_USART_ConfigAsyncMode(handle->base);

    LL_USART_Enable(handle->base);
    while(!(LL_USART_IsActiveFlag_TEACK(handle->base)));
    while(!(LL_USART_IsActiveFlag_REACK(handle->base)));

   return SDK_STATUS_SUCCESS;

        

}

size_t sdk_usart_poll_write_str_blocking(sdk_usart_handle_t *handle, const uint8_t *tx_data)
{
    size_t num_tx = 0U;

#if 1
    /* check arguments */
    sdk_assert(!((NULL == handle) || (NULL == handle->base)));
    if ((NULL == handle) || (NULL == handle->base)) {
        return SDK_STATUS_INVALID_ARGUMENT;
    }
    sdk_assert(IS_UART_INSTANCE(handle->base));
    if (!IS_UART_INSTANCE(handle->base)) {
        return SDK_STATUS_INVALID_ARGUMENT;
    }
#endif

    /* todo:Check whether usart and tx enabled is enabled */
    LL_USART_ClearFlag_TC(handle->base);

    while (*tx_data) {
        /* Wait for TXE flag to be raised */
        while (!LL_USART_IsActiveFlag_TXE(handle->base));
        /* Send a character (8bit , parity none) */
        LL_USART_TransmitData8(handle->base, *tx_data);
        tx_data++;num_tx++;
    }

    return num_tx;
}
    

size_t sdk_usart_poll_write_single_blocking(sdk_usart_handle_t *handle, uint8_t c)
{
    
#if 1
   sdk_assert(!((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)));
   if ((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   sdk_assert(IS_UART_INSTANCE(handle->base));
   if (!IS_UART_INSTANCE(handle->base)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }
#endif

   while(!(LL_USART_IsActiveFlag_TEACK(handle->base)));

   LL_USART_ClearFlag_TC(handle->base);

   while(!LL_USART_IsActiveFlag_TXE(handle->base));

   LL_USART_TransmitData8(handle->base, (uint8_t)c);

   return 1;


}


size_t sdk_usart_poll_write_blocking(sdk_usart_handle_t *handle, const uint8_t *tx_data, size_t size)
{
    size_t num_tx = 0U;

#if 1
   sdk_assert(!((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)));
   if ((NULL == handle) || (NULL == handle->base) || (NULL == handle->config)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   sdk_assert(IS_UART_INSTANCE(handle->base));
   if (!IS_UART_INSTANCE(handle->base)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }
#endif

   LL_USART_ClearFlag_TC(handle->base);

   while ((size - num_tx > 0)){
        while (!LL_USART_IsActiveFlag_TXE(handle->base));

        LL_USART_TransmitData8(handle->base, tx_data[num_tx++]);
   }
    
   return num_tx;
}

size_t sdk_usart_poll_read_blocking(sdk_usart_handle_t *handle, uint8_t *rx_data, const size_t size)
{
    size_t num_rx = 0U;

#if 1
    /* check arguments */
    sdk_assert(!((NULL == handle) || (NULL == handle->base)));
    if ((NULL == handle) || (NULL == handle->base)) {
        return SDK_STATUS_INVALID_ARGUMENT;
    }
    sdk_assert(IS_UART_INSTANCE(handle->base));
    if (!IS_UART_INSTANCE(handle->base)) {
        return SDK_STATUS_INVALID_ARGUMENT;
    }
#endif

    while ((size - num_rx > 0)) {
        /* Clear overrun error flag */
        if (LL_USART_IsActiveFlag_ORE(handle->base)) {
            LL_USART_ClearFlag_ORE(handle->base);
        }

        /* block till char reception */
        while (!LL_USART_IsActiveFlag_RXNE(handle->base));
        rx_data[num_rx++] = LL_USART_ReceiveData8(handle->base);

    }

    return num_rx;
}

 sdk_status_t sdk_usart_init_it_handle(sdk_usart_handle_t *handle,
                                     IRQn_Type irqn,
                                     uint32_t  irqn_prio,
                                     sdk_usart_transfer_callback_t callback,
                                     void *user_data)
{
       /* Check 'base' */
   sdk_assert(!((NULL == handle) || (NULL == handle->handle)));
   if ((NULL == handle) || (NULL == handle->base)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   sdk_assert(IS_UART_INSTANCE(handle->base));
   if (!IS_UART_INSTANCE(handle->base)) {
       return SDK_STATUS_INVALID_ARGUMENT;
   }

   if(irqn > 0) {
       handle->irqn = irqn;
       /* Set the TX/RX state. */
       handle->rx_state = SDK_USART_RX_IDLE;
       handle->tx_state = SDK_USART_TX_IDLE;
       /* Set the callback and user data. */
       handle->callback = callback;
       handle->user_data = user_data;
       /* Set priority for USART */
       NVIC_SetPriority(handle->irqn, irqn_prio);/*to-do handle prio should be valid*/
       /* Enable interrupt in NVIC. */
       /* enable peripheral IRQn */
       NVIC_EnableIRQ(handle->irqn);
   }

   return SDK_STATUS_SUCCESS;

}

size_t sdk_usart_get_rx_ring_buffer_length(sdk_usart_handle_t *handle)
{
    size_t size;

    /* Check arguments */
    sdk_assert(NULL != handle);

    if (handle->rx_ring_buffer_tail > handle->rx_ring_buffer_head) {
        size = (size_t)(handle->rx_ring_buffer_head + handle->rx_ring_buffer_size - handle->rx_ring_buffer_tail);
    }else {
        size = (size_t)(handle->rx_ring_buffer_head - handle->rx_ring_buffer_tail);
    }

    return size;
}

static bool sdk_usart_is_rx_ring_buffer_full(sdk_usart_handle_t *handle)
{
    bool full;

    /* Check arguments */
    sdk_assert(NULL != handle);
    if (sdk_usart_get_rx_ring_buffer_length(handle) == (handle->rx_ring_buffer_size - 1U)) {
        full = true;
    }else {
        full = false;
    }

    return full;
}

void sdk_usart_handle_irq(sdk_usart_handle_t *handle)
{
    /* Check arguments */
    sdk_assert((NULL != base) && (NULL != handle));
    bool receiveEnabled = (handle->rx_data_size) || (handle->rx_ring_buffer);
    bool sendEnabled = handle->tx_data_size;
    if( (LL_USART_IsActiveFlag_PE(handle->base) && LL_USART_IsEnabledIT_PE(handle->base))            /* Parity error    */
    //      || (LL_USART_IsActiveFlag_RTO(handle->base) && LL_USART_IsEnabledIT_RTO(handle->base))   /* Receiver timeout*/
            || (LL_USART_IsEnabledIT_ERROR(handle->base) && LL_USART_IsActiveFlag_FE(handle->base))  /* Framing error   */
            || (LL_USART_IsEnabledIT_ERROR(handle->base) && LL_USART_IsActiveFlag_ORE(handle->base)) /* Overrun error   */
            || (LL_USART_IsEnabledIT_ERROR(handle->base) && LL_USART_IsActiveFlag_NE(handle->base))) /* Noise detection */ {

        /* Flags clearing */
        LL_USART_ClearFlag_PE(handle->base);
    //  LL_USART_ClearFlag_RTO(handle->base);
        LL_USART_ClearFlag_FE(handle->base);
        LL_USART_ClearFlag_ORE(handle->base);
        LL_USART_ClearFlag_NE(handle->base);

        /* Trigger callback. */
        if (handle->callback) {
            handle->callback(handle, SDK_STATUS_USART_RX_ERROR, handle->user_data);
        }
    }
#if 0
      while ((receiveEnabled && ((LL_USART_IsActiveFlag_RXNE(handle->base) && LL_USART_IsEnabledIT_RXNE(handle->base)))) ||
               (sendEnabled && ((LL_USART_IsEnabledIT_TXE(handle->base) && LL_USART_IsActiveFlag_TXE(handle->base))))) {
#endif
    
          if(receiveEnabled && ((LL_USART_IsActiveFlag_RXNE(handle->base) && LL_USART_IsEnabledIT_RXNE(handle->base)))) {
            
              if(handle->rx_data_size) {
                  *handle->rx_data = LL_USART_ReceiveData8(handle->base);
                  handle->rx_data_size--;
                  handle->rx_data++;
                  receiveEnabled = ((handle->rx_data_size != 0) || (handle->rx_ring_buffer));
                  
                  if (!handle->rx_data_size) {

                      if (!handle->rx_ring_buffer) {
                            LL_USART_DisableIT_PE(handle->base);
                            LL_USART_DisableIT_RXNE(handle->base);
                            LL_USART_DisableIT_ERROR(handle->base);

                      }

                       handle->rx_state = SDK_USART_RX_IDLE;
                       if (handle->callback) {
                           handle->callback(handle, SDK_STATUS_USART_RX_IDLE, handle->user_data);

                  }
              }

              }else {

                  if (handle->rx_ring_buffer){
                      if(sdk_usart_is_rx_ring_buffer_full(handle)){
                          if(handle->callback) {
                              handle->callback(handle, SDK_STATUS_USART_RX_RING_BUFFER_OVERRUN, handle->user_data);
                          }
            
                      }
                      if (sdk_usart_is_rx_ring_buffer_full(handle)) {
                        
                          if(handle->rx_ring_buffer_tail + 1U == handle->rx_ring_buffer_size) {
                            handle->rx_ring_buffer_tail  = 0U;
                            
                      
                      }else {
                        handle->rx_ring_buffer_tail++;
                      }

                  }
                  handle->rx_ring_buffer[handle->rx_ring_buffer_head] = LL_USART_ReceiveData8(handle->base);
                  if (handle->rx_ring_buffer_head +1U == handle->rx_ring_buffer_size) {
                    handle->rx_ring_buffer_head = 0U;
                  }
                  else {
                      handle->rx_ring_buffer_head++;
                  }
              }

            }
              
        }


        /* Send data */
           if (sendEnabled && ((LL_USART_IsEnabledIT_TXE(handle->base) && LL_USART_IsActiveFlag_TXE(handle->base)))) {
   
               LL_USART_TransmitData8(handle->base, *handle->tx_data);
               handle->tx_data_size--;
               handle->tx_data++;
               sendEnabled = handle->tx_data_size != 0;
               if (!sendEnabled) {
                   LL_USART_DisableIT_TXE(handle->base); //clear txe*/
                   handle->tx_state = SDK_USART_TX_IDLE;
                   if (handle->callback) {
                       handle->callback(handle, SDK_STATUS_USART_TX_IDLE, handle->user_data);
                   }
               }
           }

#if 0
    }
#endif
#if 0
if(LL_USART_IsEnabledIT_TC(handle->base) && LL_USART_IsActiveFlag_TC(handle->base)) {
    LL_USART_ClearFlag_TC(handle->base);
    }
#endif

}

void sdk_usart_start_read_ring_buffer(sdk_usart_handle_t *handle, uint8_t *ring_buffer, size_t ring_buffer_size)
 {
     /* Check arguments */
     sdk_assert(NULL != handle);
     sdk_assert(NULL != ring_buffer);
 
     /* Setup the ringbuffer address */
     handle->rx_ring_buffer = ring_buffer;
     handle->rx_ring_buffer_size = ring_buffer_size;
     handle->rx_ring_buffer_head = 0U;
     handle->rx_ring_buffer_tail = 0U;
 
     /*TODO:stm32 */
     /* ring buffer is ready we can start receiving data */
     //LL_USART_EnableIT_RXNE(handle->base);
     LL_USART_EnableIT_IDLE(handle->base);
     //LL_USART_EnableIT_ERROR(handle->base);
 }


sdk_status_t sdk_usart_write_non_blocking(sdk_usart_handle_t *handle, sdk_usart_transfer_t *xfer)
 {
     /* Check arguments */
     sdk_assert(!((NULL == handle) || (NULL == handle->base) || (NULL == xfer)));
     if ((NULL == handle) || (NULL == handle->base) || (NULL == xfer)) {
         return SDK_STATUS_INVALID_ARGUMENT;
     }
     /* Check xfer members */
     sdk_assert(!((0 == xfer->data_size) || (NULL == xfer->data)));
     if ((0 == xfer->data_size) || (NULL == xfer->data)) {
         return SDK_STATUS_INVALID_ARGUMENT;
     }
     
     /* Return error if current TX busy. */
     if (SDK_USART_TX_BUSY == handle->tx_state) {
         return SDK_STATUS_USART_TX_BUSY;
     }else {
         handle->tx_data = xfer->data;
         handle->tx_data_size = xfer->data_size;
         handle->tx_data_size_all = xfer->data_size;
         handle->tx_state = SDK_USART_TX_BUSY;
 
         /* Enable transmiter interrupt. */
         //base->FIFOINTENSET |= USART_FIFOINTENSET_TXLVL_MASK;
         LL_USART_EnableIT_TXE(handle->base);
     }
     return SDK_STATUS_SUCCESS;
 }


void sdk_usart1_init()
{

    LL_USART_InitTypeDef USART_InitStruct = {0};
    BSP_USART1_CLK_ENABLE();
    BSP_USART1_CLK_SOURCE();
    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART1, &USART_InitStruct);
/*
    LL_USART_SetTXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_SetRXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_DisableFIFO(USART1);
*/

    LL_USART_ConfigAsyncMode(USART1);

    LL_USART_Enable(USART1);


#ifdef    __SDK_USART1_INTRUPT__
    LL_USART_EnableIT_IDLE(USART1);
    NVIC_EnableIRQ(USART1_IRQn);

    LL_USART_EnableIT_RXNE(USART1);
    NVIC_SetPriority(BSP_USART1_IRQn,BSP_USART1_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART1_IRQn);
#endif  //__SDK_USART1_INTRUPT__

}


void sdk_usart2_init()
{

    LL_USART_InitTypeDef USART_InitStruct = {0};
    BSP_USART2_CLK_ENABLE();
    BSP_USART2_CLK_SOURCE();
    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART2, &USART_InitStruct);

    LL_USART_SetTXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_SetRXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_DisableFIFO(USART1);


    LL_USART_ConfigAsyncMode(USART2);

    LL_USART_Enable(USART2);

#ifdef    __SDK_USART2_INTRUPT__
    LL_USART_EnableIT_RXNE(USART2);
    NVIC_SetPriority(BSP_USART2_IRQn,BSP_USART2_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART2_IRQn);
#endif  //__SDK_USART2_INTRUPT__

}

/*

void sdk_usart2_init()
{
    LL_USART_InitTypeDef USART_InitStruct = {0};

    BSP_USART2_CLK_ENABLE();
    BSP_USART2_CLK_SOURCE();

    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART2, &USART_InitStruct);

    LL_USART_ConfigAsyncMode(USART2);
    LL_USART_Enable(USART2);

    if (!(RCC->APBENR1 & RCC_APBENR1_USART2EN))
        usart2_tx_str("USART2 clock disabled!\r\n");
    else
        usart2_tx_str("USART2 clock enabled!\r\n");

    LL_USART_EnableIT_RXNE_RXFNE(USART2);      // ✅ Correct USART
    NVIC_SetPriority(BSP_USART2_IRQn, BSP_USART2_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART2_IRQn);
}


*/
void sdk_usart3_init()
{

    LL_USART_InitTypeDef USART_InitStruct = {0};
    BSP_USART3_CLK_ENABLE();
    BSP_USART3_CLK_SOURCE();
    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART3, &USART_InitStruct);
/*
    LL_USART_SetTXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_SetRXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_DisableFIFO(USART1);
*/

    LL_USART_ConfigAsyncMode(USART3);

    LL_USART_Enable(USART3);

    

#ifdef    __SDK_USART3_INTRUPT__
    LL_USART_EnableIT_RXNE(USART3);
    NVIC_SetPriority(BSP_USART3_IRQn,BSP_USART3_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART3_IRQn);
#endif  //__SDK_USART3_INTRUPT__

}


void sdk_usart4_init()
{

    LL_USART_InitTypeDef USART_InitStruct = {0};
    BSP_USART4_CLK_ENABLE();
    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART4, &USART_InitStruct);
/*
    LL_USART_SetTXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_SetRXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_DisableFIFO(USART1);
*/

    LL_USART_ConfigAsyncMode(USART4);

#ifdef    __SDK_USART4_INTRUPT__
    LL_USART_EnableIT_RXNE(USART4);
    NVIC_SetPriority(BSP_USART4_IRQn,BSP_USART4_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART4_IRQn);
#endif  //__SDK_USART4_INTRUPT__

}


void sdk_usart5_init()
{

    LL_USART_InitTypeDef USART_InitStruct = {0};
    BSP_USART5_CLK_ENABLE();
    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART5, &USART_InitStruct);
/*
    LL_USART_SetTXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_SetRXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_DisableFIFO(USART1);
*/

    LL_USART_ConfigAsyncMode(USART5);

    LL_USART_Enable(USART5);

#ifdef    __SDK_USART5_INTRUPT__
    LL_USART_EnableIT_RXNE(USART5);
    NVIC_SetPriority(BSP_USART5_IRQn,BSP_USART5_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART5_IRQn);
#endif  //__SDK_USART5_INTRUPT__


}


void sdk_usart6_init()
{

    LL_USART_InitTypeDef USART_InitStruct = {0};
    BSP_USART6_CLK_ENABLE();
    USART_InitStruct.PrescalerValue = LL_USART_PRESCALER_DIV1;
    USART_InitStruct.BaudRate = 115200;
    USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
    USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
    USART_InitStruct.Parity = LL_USART_PARITY_NONE;
    USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
    USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
    LL_USART_Init(USART6, &USART_InitStruct);
/*
    LL_USART_SetTXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_SetRXFIFOThreshold(USART1, LL_USART_FIFOTHRESHOLD_1_8);
    LL_USART_DisableFIFO(USART1);
*/

    LL_USART_ConfigAsyncMode(USART6);

    LL_USART_Enable(USART6);

#ifdef    __SDK_USART6_INTRUPT__
    LL_USART_EnableIT_RXNE(USART6);
    NVIC_SetPriority(BSP_USART6_IRQn,BSP_USART6_IRQn_PRIO);
    NVIC_EnableIRQ(BSP_USART6_IRQn);
#endif  //__SDK_USART6_INTRUPT__

}

