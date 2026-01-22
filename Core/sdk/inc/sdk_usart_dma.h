#ifndef __SDK_USART_DMA_H__
#define __SDK_USART_DMA_H__

#include "sdk_common.h"

//void dma_usart1_tx_init(uint8_t *buf, uint16_t len);

void usart1_dma_send(uint8_t *buf, uint16_t len);
void usart1_dma_rec(uint8_t *buf, uint16_t len);
#endif  // __SDK_USART_DMA_H__
