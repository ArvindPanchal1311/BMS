/*
 * uart_dma.c
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */


#include <drv_uart_dma.h>
#include "stm32f3xx_hal_uart.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

extern UART_HandleTypeDef huart2;

/* DMA receive buffer */
static uint8_t rx_dma_buffer[UART_DMA_RX_BUFFER_SIZE];

/* Software receive ring buffer */
static uint8_t rx_ring_buffer[UART_DMA_RX_RING_SIZE];

static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;

/* Position already processed in DMA buffer */
static volatile uint16_t rx_dma_old_position = 0;

/* DMA transmit buffer */
static uint8_t tx_dma_buffer[UART_DMA_TX_BUFFER_SIZE];

/* ---------------- TX queue ---------------- */
static uint8_t tx_ring[UART_DMA_TX_RING_SIZE];
static volatile uint16_t tx_head = 0;      /* next write position       */
static volatile uint16_t tx_tail = 0;      /* oldest byte not yet sent  */
static volatile uint16_t tx_dma_len = 0;   /* bytes currently in DMA    */
static volatile uint8_t  tx_busy = 0;
static volatile uint32_t tx_dropped = 0;

uint32_t DRV_UART_DMA_GetTxDropped(void)
{
    return tx_dropped;
}

/* -------------------------------------------------------
 * Internal function: Store received byte in ring buffer
 * ------------------------------------------------------- */
static void UART_DMA_RingPush(uint8_t data)
{
    uint16_t next_head;

    next_head = (rx_head + 1U) % UART_DMA_RX_RING_SIZE;

    /* Buffer full: discard new byte */
    if (next_head == rx_tail)
    {
        return;
    }

    rx_ring_buffer[rx_head] = data;

    rx_head = next_head;
}


/* -------------------------------------------------------
 * Initialize UART DMA reception
 * ------------------------------------------------------- */
void DRV_UART_DMA_Init(void)
{
    rx_head = 0;
    rx_tail = 0;

    rx_dma_old_position = 0;

    tx_busy = 0;

    memset(rx_dma_buffer, 0, sizeof(rx_dma_buffer));

    HAL_UARTEx_ReceiveToIdle_DMA(&huart2,
                                 rx_dma_buffer,
                                 UART_DMA_RX_BUFFER_SIZE);
}

/* Must be called with interrupts disabled (or from the ISR) */
static HAL_StatusTypeDef UART_DMA_TxStartNext(void)
{
    uint16_t head = tx_head;
    uint16_t tail = tx_tail;
    uint16_t chunk;
    HAL_StatusTypeDef status;

    if (head == tail)
    {
        tx_busy = 0U;
        return HAL_OK;
    }

    /* DMA needs contiguous memory: send up to the end of the ring,
       the remainder goes in the next transfer */
    chunk = (head > tail) ? (uint16_t)(head - tail)
                          : (uint16_t)(UART_DMA_TX_RING_SIZE - tail);

    tx_dma_len = chunk;
    tx_busy = 1U;

    status = HAL_UART_Transmit_DMA(&huart2, &tx_ring[tail], chunk);

    if (status != HAL_OK)
    {
        tx_busy = 0U;
        tx_dma_len = 0U;
    }
    return status;
}

/* -------------------------------------------------------
 * UART DMA transmit
 * ------------------------------------------------------- */
HAL_StatusTypeDef DRV_UART_DMA_Write(const char *data)
{
    uint16_t length, used, space, i;
    uint32_t primask;

    if (data == NULL)
    {
        return HAL_ERROR;
    }

    length = (uint16_t)strlen(data);

    if ((length == 0U) || (length >= UART_DMA_TX_RING_SIZE))
    {
        return HAL_ERROR;
    }

    primask = __get_PRIMASK();
    __disable_irq();

    used  = (uint16_t)((tx_head - tx_tail + UART_DMA_TX_RING_SIZE)
                        % UART_DMA_TX_RING_SIZE);
    space = (uint16_t)(UART_DMA_TX_RING_SIZE - 1U - used);

    /* All-or-nothing: never store half a log line */
    if (length > space)
    {
        tx_dropped++;
        __set_PRIMASK(primask);
        return HAL_BUSY;                  /* queue full */
    }

    for (i = 0; i < length; i++)
    {
        tx_ring[tx_head] = (uint8_t)data[i];
        tx_head = (uint16_t)((tx_head + 1U) % UART_DMA_TX_RING_SIZE);
    }

    if (tx_busy == 0U)
    {
        (void)UART_DMA_TxStartNext();     /* data stays queued if this fails */
    }

    __set_PRIMASK(primask);
    return HAL_OK;
}


/* -------------------------------------------------------
 * write formatted data to serial
 * ------------------------------------------------------- */
HAL_StatusTypeDef DRV_UART_DMA_Printf(const char *format, ...)
{
    char buffer[UART_DMA_TX_BUFFER_SIZE];

    va_list args;

    if (format == NULL)
    {
        return HAL_ERROR;
    }

    va_start(args, format);

    int length = vsnprintf(buffer, sizeof(buffer), format, args);

    va_end(args);

    if (length < 0)
    {
        return HAL_ERROR;
    }

    if (length >= sizeof(buffer))
    {
        return HAL_ERROR;
    }

    return DRV_UART_DMA_Write(buffer);
}


/* -------------------------------------------------------
 * Read received bytes from software ring buffer
 * ------------------------------------------------------- */
uint16_t DRV_UART_DMA_Read(uint8_t *data, uint16_t max_length)
{
    uint16_t count = 0;

    if (data == NULL || max_length == 0U)
    {
        return 0;
    }

    while ((rx_tail != rx_head) && (count < max_length))
    {
        data[count] = rx_ring_buffer[rx_tail];

        rx_tail = (rx_tail + 1U) % UART_DMA_RX_RING_SIZE;

        count++;
    }

    return count;
}


/* -------------------------------------------------------
 * UART Receive-to-IDLE DMA callback
 * ------------------------------------------------------- */

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart,
                                uint16_t Size)
{
    uint16_t new_position;
    uint16_t old_position;
    uint16_t i;

    if (huart->Instance != USART2)
    {
        return;
    }

    new_position = Size % UART_DMA_RX_BUFFER_SIZE;
    old_position = rx_dma_old_position;

    if (Size == UART_DMA_RX_BUFFER_SIZE)
    {
        new_position = 0U;
    }

    if (new_position >= old_position)
    {
        for (i = old_position; i < new_position; i++)
        {
            UART_DMA_RingPush(rx_dma_buffer[i]);
        }
    }
    else
    {
        for (i = old_position; i < UART_DMA_RX_BUFFER_SIZE; i++)
        {
            UART_DMA_RingPush(rx_dma_buffer[i]);
        }

        for (i = 0; i < new_position; i++)
        {
            UART_DMA_RingPush(rx_dma_buffer[i]);
        }
    }

    rx_dma_old_position = new_position;
}



/* -------------------------------------------------------
 * UART transmit complete callback
 * ------------------------------------------------------- */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        /* Release the bytes that were just sent */
        tx_tail = (uint16_t)((tx_tail + tx_dma_len) % UART_DMA_TX_RING_SIZE);
        tx_dma_len = 0U;

        (void)UART_DMA_TxStartNext();     /* chain next chunk, or go idle */
    }
}





