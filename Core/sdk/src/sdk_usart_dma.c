#include "sdk_usart_dma.h"

static void dma_usart1_tx_init(uint8_t *buf, uint16_t len)
{
   LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA1);

    LL_DMA_DisableChannel(DMA1, LL_DMA_CHANNEL_1);

    LL_DMAMUX_SetRequestID(
        DMAMUX1,
        LL_DMAMUX_CHANNEL_0,
        LL_DMAMUX_REQ_USART1_TX
    );

    LL_DMA_SetPeriphRequest(DMA1, LL_DMA_CHANNEL_1, LL_DMAMUX_REQ_USART1_TX);
    LL_DMA_SetDataTransferDirection(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_DIRECTION_MEMORY_TO_PERIPH
    );
    LL_DMA_SetChannelPriorityLevel(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_PRIORITY_LOW
    );
    LL_DMA_SetMode(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_MODE_NORMAL
    );
    LL_DMA_SetPeriphIncMode(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_PERIPH_NOINCREMENT
    );
    LL_DMA_SetMemoryIncMode(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_MEMORY_INCREMENT
    );
    LL_DMA_SetPeriphSize(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_PDATAALIGN_BYTE
    );
    LL_DMA_SetMemorySize(
        DMA1, LL_DMA_CHANNEL_1, LL_DMA_MDATAALIGN_BYTE
    );

    LL_DMA_SetPeriphAddress(
        DMA1,
        LL_DMA_CHANNEL_1,
        (uint32_t)&USART1->TDR
    );
    LL_DMA_SetMemoryAddress(
        DMA1,
        LL_DMA_CHANNEL_1,
        (uint32_t)buf
    );
    LL_DMA_SetDataLength(
        DMA1,
        LL_DMA_CHANNEL_1,
        len
    );

    /* Enable USART DMA TX */
    LL_USART_EnableDMAReq_TX(USART1);

    /* Enable DMA channel */
    LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_1);
}


void usart1_dma_rec(uint8_t *buf, uint16_t len)
{

    LL_DMA_DisableChannel(DMA1, LL_DMA_CHANNEL_2);

    LL_DMAMUX_SetRequestID(
        DMAMUX1,
        LL_DMAMUX_CHANNEL_1,
        LL_DMAMUX_REQ_USART1_RX
    );

     /* USART1_RX Init */
     LL_DMA_SetPeriphRequest(DMA1, LL_DMA_CHANNEL_2, LL_DMAMUX_REQ_USART1_RX);

     LL_DMA_SetDataTransferDirection(DMA1, LL_DMA_CHANNEL_2, LL_DMA_DIRECTION_PERIPH_TO_MEMORY);

     LL_DMA_SetChannelPriorityLevel(DMA1, LL_DMA_CHANNEL_2, LL_DMA_PRIORITY_LOW);

     LL_DMA_SetMode(DMA1, LL_DMA_CHANNEL_2, LL_DMA_MODE_NORMAL);

     LL_DMA_SetPeriphIncMode(DMA1, LL_DMA_CHANNEL_2, LL_DMA_PERIPH_NOINCREMENT);

     LL_DMA_SetMemoryIncMode(DMA1, LL_DMA_CHANNEL_2, LL_DMA_MEMORY_INCREMENT);

     LL_DMA_SetPeriphSize(DMA1, LL_DMA_CHANNEL_2, LL_DMA_PDATAALIGN_BYTE);

     LL_DMA_SetMemorySize(DMA1, LL_DMA_CHANNEL_2, LL_DMA_MDATAALIGN_BYTE);

    LL_DMA_SetPeriphAddress(
        DMA1,
        LL_DMA_CHANNEL_2,
        (uint32_t)&USART1->RDR
    );
    LL_DMA_SetMemoryAddress(
        DMA1,
        LL_DMA_CHANNEL_2,
        (uint32_t)buf
    );
    LL_DMA_SetDataLength(
        DMA1,
        LL_DMA_CHANNEL_2,
        len
    );

    LL_USART_EnableDMAReq_RX(USART1);

    /* Enable DMA channel */
    LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_2);
}

void usart1_dma_send(uint8_t *buf, uint16_t len)
{
    dma_usart1_tx_init(buf, len);

    while (!LL_DMA_IsActiveFlag_TC1(DMA1));

    LL_DMA_ClearFlag_TC1(DMA1);

    LL_DMA_DisableChannel(DMA1, LL_DMA_CHANNEL_1);
}

