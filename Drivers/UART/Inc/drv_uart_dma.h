/*
 * uart_dma.h
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#ifndef DRV_UART_UART_DMA_H_
#define DRV_UART_UART_DMA_H_

#include "main.h"
#include <stdint.h>

#define UART_DMA_RX_BUFFER_SIZE    256U
#define UART_DMA_RX_RING_SIZE      512U
#define UART_DMA_TX_BUFFER_SIZE    256U   /* max size of ONE message */
#define UART_DMA_TX_RING_SIZE      2048U  /* total queue size */

void DRV_UART_DMA_Init(void);

void DRV_UART_DMA_Init(void);
HAL_StatusTypeDef DRV_UART_DMA_Write(const char *data);
HAL_StatusTypeDef DRV_UART_DMA_Printf(const char *format, ...);
uint16_t DRV_UART_DMA_Read(uint8_t *data, uint16_t max_length);
uint32_t DRV_UART_DMA_GetTxDropped(void);


#endif /* DRV_UART_UART_DMA_H_ */
