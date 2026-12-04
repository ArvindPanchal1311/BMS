/*
 * smbus.c
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#include "drv_smbus.h"
#include "stm32f3xx_hal_smbus.h"
#include <string.h>

/* Private configuration */
#define DRV_SMBUS_TX_BUFFER_SIZE    (DRV_SMBUS_MAX_BLOCK_SIZE + 2U)
#define DRV_SMBUS_RX_BUFFER_SIZE    (DRV_SMBUS_MAX_BLOCK_SIZE + 1U)

/* Transaction type */
typedef enum
{
    DRV_SMBUS_TRANSACTION_NONE = 0,
    DRV_SMBUS_TRANSACTION_WORD_READ,
    DRV_SMBUS_TRANSACTION_BLOCK_READ,
    DRV_SMBUS_TRANSACTION_WRITE
} DRV_SMBUS_Transaction_t;

/* Transaction states */
typedef enum
{
    DRV_SMBUS_STATE_IDLE = 0,
    DRV_SMBUS_STATE_TX_COMMAND,
    DRV_SMBUS_STATE_RX_WORD,
    DRV_SMBUS_STATE_TX_DATA,
    DRV_SMBUS_STATE_RX_BLOCK_LENGTH,
    DRV_SMBUS_STATE_RX_BLOCK_DATA
} DRV_SMBUS_State_t;

/* Driver context */
typedef struct
{
    SMBUS_HandleTypeDef *handle;

    DRV_SMBUS_Transaction_t transaction;

    DRV_SMBUS_State_t state;

    uint8_t deviceAddress;
    uint8_t command;

    uint8_t txBuffer[DRV_SMBUS_TX_BUFFER_SIZE];
    uint8_t rxBuffer[DRV_SMBUS_RX_BUFFER_SIZE];

    uint8_t *blockDestination;
    uint8_t blockCapacity;

    uint16_t rxLength;

    DRV_SMBUS_Callback callback;
    void *callbackContext;

} DRV_SMBUS_Context_t;

static DRV_SMBUS_Context_t smbus;


//Reset transaction
static void DRV_SMBUS_ResetTransaction(void)
{
    smbus.transaction = DRV_SMBUS_TRANSACTION_NONE;
    smbus.state = DRV_SMBUS_STATE_IDLE;

    smbus.callback = NULL;
    smbus.callbackContext = NULL;

    smbus.blockDestination = NULL;
    smbus.blockCapacity = 0U;
    smbus.rxLength = 0U;
}


/*----------------------------------------------------------
 * Private functions
 *----------------------------------------------------------*/

static void DRV_SMBUS_Complete(HAL_StatusTypeDef status,
                               const uint8_t *data,
                               uint16_t length)
{
    DRV_SMBUS_Callback callback = smbus.callback;
    void *context = smbus.callbackContext;

    /*
     * Set driver idle before invoking user callback.
     * This allows the callback to start another transaction.
     */
    smbus.transaction = DRV_SMBUS_TRANSACTION_NONE;
    smbus.state = DRV_SMBUS_STATE_IDLE;
    smbus.callback = NULL;
    smbus.callbackContext = NULL;

    smbus.blockDestination = NULL;
    smbus.blockCapacity = 0U;
    smbus.rxLength = 0U;

    if (callback != NULL)
    {
        callback(status, data, length, context);
    }
}


static HAL_StatusTypeDef DRV_SMBUS_StartTransmit(uint16_t length,
                                                 uint32_t frameOption)
{
    return HAL_SMBUS_Master_Transmit_IT(
        smbus.handle,
        (uint16_t)(smbus.deviceAddress << 1),
        smbus.txBuffer,
        length,
        frameOption
    );
}


static HAL_StatusTypeDef DRV_SMBUS_StartReceive(uint8_t *buffer,
                                                 uint16_t length,
                                                 uint32_t frameOption)
{
    return HAL_SMBUS_Master_Receive_IT(
        smbus.handle,
        (uint16_t)(smbus.deviceAddress << 1),
        buffer,
        length,
        frameOption
    );
}


static HAL_StatusTypeDef DRV_SMBUS_CheckRequest(uint8_t deviceAddress)
{
    if (smbus.handle == NULL)
    {
        return HAL_ERROR;
    }

    if (deviceAddress > 0x7FU)
    {
        return HAL_ERROR;
    }

    if (smbus.state != DRV_SMBUS_STATE_IDLE)
    {
        return HAL_BUSY;
    }

    return HAL_OK;
}


/*----------------------------------------------------------
 * Initialization
 *----------------------------------------------------------*/

HAL_StatusTypeDef DRV_SMBUS_Init(SMBUS_HandleTypeDef *hsmbus)
{
    if (hsmbus == NULL)
    {
        return HAL_ERROR;
    }

    memset(&smbus, 0, sizeof(smbus));

    smbus.handle = hsmbus;
    smbus.state = DRV_SMBUS_STATE_IDLE;

    /*
     * Peripheral is already initialized by CubeMX/HAL.
     * Do not call HAL_SMBUS_Init() here.
     */

    return HAL_OK;
}


/*----------------------------------------------------------
 * Read Word
 *----------------------------------------------------------*/

HAL_StatusTypeDef DRV_SMBUS_ReadWord(uint8_t deviceAddress,
                                     uint8_t command,
                                     DRV_SMBUS_Callback callback,
                                     void *context)
{
    HAL_StatusTypeDef status;

    status = DRV_SMBUS_CheckRequest(deviceAddress);

    if (status != HAL_OK)
    {
        return status;
    }

    smbus.deviceAddress = deviceAddress;
    smbus.command = command;

    smbus.callback = callback;
    smbus.callbackContext = context;

    smbus.txBuffer[0] = command;

    smbus.transaction = DRV_SMBUS_TRANSACTION_WORD_READ;

    smbus.state = DRV_SMBUS_STATE_TX_COMMAND;

    status = DRV_SMBUS_StartTransmit(
        1U,
        SMBUS_FIRST_FRAME
    );

    if (status != HAL_OK)
    {
		DRV_SMBUS_ResetTransaction();
		
    }

    return status;
}


/*----------------------------------------------------------
 * Write Word
 *----------------------------------------------------------*/

HAL_StatusTypeDef DRV_SMBUS_WriteWord(uint8_t deviceAddress,
                                      uint8_t command,
                                      uint16_t value,
                                      DRV_SMBUS_Callback callback,
                                      void *context)
{
    HAL_StatusTypeDef status;

    status = DRV_SMBUS_CheckRequest(deviceAddress);

    if (status != HAL_OK)
    {
        return status;
    }

    smbus.deviceAddress = deviceAddress;
    smbus.command = command;

    smbus.callback = callback;
    smbus.callbackContext = context;

    /* SMBus word data is little-endian */
    smbus.txBuffer[0] = command;
    smbus.txBuffer[1] = (uint8_t)(value & 0xFFU);
    smbus.txBuffer[2] = (uint8_t)((value >> 8) & 0xFFU);

    smbus.transaction = DRV_SMBUS_TRANSACTION_WRITE;

    smbus.state = DRV_SMBUS_STATE_TX_DATA;

    status = DRV_SMBUS_StartTransmit(
        3U,
        SMBUS_FIRST_AND_LAST_FRAME_NO_PEC
    );

    if (status != HAL_OK)
    {
        DRV_SMBUS_ResetTransaction();
		
    }

    return status;
}


/*----------------------------------------------------------
 * Read Block
 *----------------------------------------------------------*/

HAL_StatusTypeDef DRV_SMBUS_ReadBlock(uint8_t deviceAddress,
                                      uint8_t command,
                                      uint8_t *data,
                                      uint8_t capacity,
                                      DRV_SMBUS_Callback callback,
                                      void *context)
{
    HAL_StatusTypeDef status;

    if ((data == NULL) || (capacity == 0U))
    {
        return HAL_ERROR;
    }

    if (capacity > DRV_SMBUS_MAX_BLOCK_SIZE)
    {
        return HAL_ERROR;
    }

    status = DRV_SMBUS_CheckRequest(deviceAddress);

    if (status != HAL_OK)
    {
        return status;
    }

    smbus.deviceAddress = deviceAddress;
    smbus.command = command;

    smbus.blockDestination = data;
    smbus.blockCapacity = capacity;

    smbus.callback = callback;
    smbus.callbackContext = context;

    smbus.txBuffer[0] = command;

    smbus.transaction = DRV_SMBUS_TRANSACTION_BLOCK_READ;

    smbus.state = DRV_SMBUS_STATE_TX_COMMAND;

    status = DRV_SMBUS_StartTransmit(
        1U,
        SMBUS_FIRST_FRAME
    );

    if (status != HAL_OK)
    {
        DRV_SMBUS_ResetTransaction();
		
    }

    return status;
}


/*----------------------------------------------------------
 * Write Block
 *----------------------------------------------------------*/

HAL_StatusTypeDef DRV_SMBUS_WriteBlock(uint8_t deviceAddress,
                                       uint8_t command,
                                       const uint8_t *data,
                                       uint8_t length,
                                       DRV_SMBUS_Callback callback,
                                       void *context)
{
    HAL_StatusTypeDef status;

    if ((data == NULL) || (length == 0U))
    {
        return HAL_ERROR;
    }

    if (length > DRV_SMBUS_MAX_BLOCK_SIZE)
    {
        return HAL_ERROR;
    }

    status = DRV_SMBUS_CheckRequest(deviceAddress);

    if (status != HAL_OK)
    {
        return status;
    }

    smbus.deviceAddress = deviceAddress;
    smbus.command = command;

    smbus.callback = callback;
    smbus.callbackContext = context;

    smbus.txBuffer[0] = command;
    smbus.txBuffer[1] = length;

    memcpy(&smbus.txBuffer[2], data, length);

    smbus.transaction = DRV_SMBUS_TRANSACTION_WRITE;

    smbus.state = DRV_SMBUS_STATE_TX_DATA;

    status = DRV_SMBUS_StartTransmit(
        (uint16_t)(length + 2U),
        SMBUS_FIRST_AND_LAST_FRAME_NO_PEC
    );

    if (status != HAL_OK)
    {
        DRV_SMBUS_ResetTransaction();
    }

    return status;
}


/*----------------------------------------------------------
 * HAL TX Complete Callback
 *----------------------------------------------------------*/

void HAL_SMBUS_MasterTxCpltCallback(SMBUS_HandleTypeDef *hsmbus)
{
    HAL_StatusTypeDef status;

    if (hsmbus != smbus.handle)
    {
        return;
    }

    switch (smbus.state)
    {
        case DRV_SMBUS_STATE_TX_COMMAND:

            if (smbus.transaction == DRV_SMBUS_TRANSACTION_WORD_READ)
            {
                smbus.state = DRV_SMBUS_STATE_RX_WORD;

                status = DRV_SMBUS_StartReceive(
                    smbus.rxBuffer,
                    2U,
                    SMBUS_LAST_FRAME_NO_PEC
                );
            }
            else if (smbus.transaction == DRV_SMBUS_TRANSACTION_BLOCK_READ)
            {
                smbus.state = DRV_SMBUS_STATE_RX_BLOCK_LENGTH;

                status = DRV_SMBUS_StartReceive(
                    smbus.rxBuffer,
                    1U,
                    SMBUS_NEXT_FRAME
                );
            }
            else
            {
                DRV_SMBUS_Complete(HAL_ERROR, NULL, 0U);
                return;
            }

            if (status != HAL_OK)
            {
                DRV_SMBUS_Complete(status, NULL, 0U);
            }

            break;


        case DRV_SMBUS_STATE_TX_DATA:

            /* Word or block write completed */
            DRV_SMBUS_Complete(HAL_OK, NULL, 0U);

            break;


        default:
            break;
    }
}

/*----------------------------------------------------------
 * HAL RX Complete Callback
 *----------------------------------------------------------*/

void HAL_SMBUS_MasterRxCpltCallback(SMBUS_HandleTypeDef *hsmbus)
{
    HAL_StatusTypeDef status;
    uint8_t blockLength;

    if (hsmbus != smbus.handle)
    {
        return;
    }

    switch (smbus.state)
    {
        case DRV_SMBUS_STATE_RX_WORD:

            /*
             * Word Read completed.
             * rxBuffer[0] = LSB
             * rxBuffer[1] = MSB
             */

            DRV_SMBUS_Complete(
                HAL_OK,
                smbus.rxBuffer,
                2U
            );

            break;


        case DRV_SMBUS_STATE_RX_BLOCK_LENGTH:

            /*
             * First byte contains block length.
             */

            blockLength = smbus.rxBuffer[0];

            if ((blockLength == 0U) ||
                (blockLength > DRV_SMBUS_MAX_BLOCK_SIZE) ||
                (blockLength > smbus.blockCapacity))
            {
                DRV_SMBUS_Complete(HAL_ERROR, NULL, 0U);
                break;
            }

            smbus.rxLength = blockLength;

            smbus.state = DRV_SMBUS_STATE_RX_BLOCK_DATA;

            /*
             * Receive actual block payload.
             */

            status = DRV_SMBUS_StartReceive(
                &smbus.rxBuffer[1],
                blockLength,
                SMBUS_LAST_FRAME_NO_PEC
            );

            if (status != HAL_OK)
            {
                DRV_SMBUS_Complete(status, NULL, 0U);
            }

            break;


        case DRV_SMBUS_STATE_RX_BLOCK_DATA:

            /*
             * Payload received.
             * Copy data to caller's buffer.
             */

            memcpy(
                smbus.blockDestination,
                &smbus.rxBuffer[1],
                smbus.rxLength
            );

            DRV_SMBUS_Complete(
                HAL_OK,
                smbus.blockDestination,
                smbus.rxLength
            );

            break;


        default:
            break;
    }
}


/*----------------------------------------------------------
 * HAL Error Callback
 *----------------------------------------------------------*/

void HAL_SMBUS_ErrorCallback(SMBUS_HandleTypeDef *hsmbus)
{
    if (hsmbus != smbus.handle)
    {
        return;
    }

    DRV_SMBUS_Complete(HAL_ERROR, NULL, 0U);
}
