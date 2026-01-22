#ifndef __SDK_USART_H__
#define __SDK_USART_H__

#include "sdk_common.h"
#include "bsp_usart.h"

/*! @brief Error codes for the USART driver. */
enum _usart_status
{
    SDK_STATUS_USART_TX_BUSY = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 0),              /*!< Transmitter is busy. */
    SDK_STATUS_USART_RX_BUSY = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 1),              /*!< Receiver is busy. */
    SDK_STATUS_USART_TX_IDLE = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 2),              /*!< USART transmitter is idle. */
    SDK_STATUS_USART_RX_IDLE = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 3),              /*!< USART receiver is idle. */
    SDK_STATUS_USART_TX_ERROR = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 7),             /*!< Error happens on txFIFO. */
    SDK_STATUS_USART_RX_ERROR = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 9),             /*!< Error happens on rxFIFO. */
    SDK_STATUS_USART_RX_RING_BUFFER_OVERRUN = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 8), /*!< Error happens on rx ring buffer */
    SDK_STATUS_USART_NOISE_ERROR = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 10),         /*!< USART noise error. */
    SDK_STATUS_USART_FRAMING_ERROR = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 11),       /*!< USART framing error. */
    SDK_STATUS_USART_PARITY_ERROR = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 12),        /*!< USART parity error. */
    SDK_STATUS_USART_INVALID_BAUDRATE = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 13), /*!< Baudrate is not support in current clock source */
    SDK_STATUS_USART_INVALID_DATA_WIDTH = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 14), /*!< Baudrate is not support in current clock source */
    SDK_STATUS_USART_INVALID_STOP_BITS = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 15), /*!< Baudrate is not support in current clock source */
    SDK_STATUS_USART_INVALID_PARITY = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 16), /*!< Baudrate is not support in current clock source */
    SDK_STATUS_USART_INVALID_TRANSFER_DIRECTION = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 17), /*!< Baudrate is not support in current clock source */
    SDK_STATUS_USART_INVALID_HARDWARE_FLOW_CONTROL = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 18), /*!< Baudrate is not support in current clock source */
    SDK_STATUS_USART_INVALID_OVER_SAMPLING = MAKE_STATUS(SDK_STATUS_GROUP_STM_USART, 19), /*!< Baudrate is not support in current clock source */
};

//#define   __SDK_USART1_INTRUPT__
//#define   __SDK_USART2_INTRUPT__ rx on dev board connected to STLK pins o
//#define   __SDK_USART3_INTRUPT__
//#define   __SDK_USART4_INTRUPT__
//#define   __SDK_USART5_INTRUPT__
//#define   __SDK_USART6_INTRUPT__

void sdk_usart1_init(void);
void sdk_usart2_init(void);
void sdk_usart3_init(void);
void sdk_usart4_init(void);
void sdk_usart5_init(void);
void sdk_usart6_init(void);

void sdk_usart_send_char(USART_TypeDef *,uint8_t *data);
void sdk_usart_send_string(USART_TypeDef *,uint8_t *);

/*! @brief USART transfer structure. */
typedef struct _sdk_usart_transfer
{
    uint8_t *data;   /*!< The buffer of data to be transfer.*/
    size_t  data_size; /*!< The byte count to be transfer. */
} sdk_usart_transfer_t;

/* Forward declaration of the handle typedef. */
typedef struct _sdk_usart_handle sdk_usart_handle_t;

/*! @brief USART transfer callback function. */
typedef void (*sdk_usart_irq_handler_t)(void);
/*! @brief USART transfer callback function. */
typedef void (*sdk_usart_transfer_callback_t)(sdk_usart_handle_t *handle, sdk_status_t status, void *userData);

/*! @brief USART handle structure. */
typedef struct _sdk_usart_handle
{
	USART_TypeDef *base;		/*!<usart base. */
	LL_USART_InitTypeDef *config;/*< usart config */

	IRQn_Type irqn;

    uint8_t *volatile tx_data;   /*!< Address of remaining data to send. */
    volatile size_t tx_data_size; /*!< Size of the remaining data to send. */
    size_t tx_data_size_all;       /*!< Size of the data to send out. */
    uint8_t *volatile rx_data;   /*!< Address of remaining data to receive. */
    volatile size_t rx_data_size; /*!< Size of the remaining data to receive. */
    size_t rx_data_size_all;       /*!< Size of the data to receive. */

    uint8_t *rx_ring_buffer;              /*!< Start address of the receiver ring buffer. */
    size_t rx_ring_buffer_size;            /*!< Size of the ring buffer. */
    volatile uint16_t rx_ring_buffer_head; /*!< Index for the driver to store received data into ring buffer. */
    volatile uint16_t rx_ring_buffer_tail; /*!< Index for the user to get data from the ring buffer. */

    sdk_usart_transfer_callback_t callback; /*!< Callback function. */
    void *user_data;                     /*!< USART callback function parameter.*/

    bool enable_rx;                        /*!< Enable RX */
    bool enable_tx;                        /*!< Enable TX */

    volatile uint8_t tx_state; /*!< TX transfer state. */
    volatile uint8_t rx_state; /*!< RX transfer state */

}sdk_usart_handle_t;

/*!
 *@breif Gets the default configuration structure.
 *
 *@parm handle USART handle pointer
 *
 *This function initializes teh usart to default configuration
 *DEFAULT_VALUES:
 *
 *   handle->config->BaudRate = 115200;
 *   handle->config->DataWidth = LL_USART_DATAWIDTH_8B;
 *   handle->config->StopBits = LL_USART_STOPBITS_1;
 *   handle->config->Parity = LL_USART_PARITY_NONE;
 *   handle->config->TransferDirection = LL_USART_DIRECTION_TX_RX;
 *   handle->config->HardwareFlowControl = LL_USART_HWCONTROL_NONE;
 *   handle->config->OverSampling = LL_USART_OVERSAMPLING_16;
 */
//sdk_status_t sdk_usart_get_default_config(sdk_usart_handle_t *handle);

/*!
 * @brief Initializes the USART handle.
 *
 * This function initializes the USART handle which can be used for other USART
 * transactional APIs. Usually, for a specified USART instance,
 * call this API once to get the initialized handle.
 *
 * @param base USART peripheral base address.
 * @param handle USART handle pointer.
 * @param callback The callback function.
 * @param userData The parameter of the callback function.
 */
sdk_status_t sdk_usart_create_handle(USART_TypeDef *base,
                                     sdk_usart_handle_t *handle,
                                     LL_USART_InitTypeDef *config
                                     );
sdk_status_t sdk_usart_init_it_handle(sdk_usart_handle_t *handle,
                                    IRQn_Type irqn,
                                    uint32_t  irqn_prio,
                                    sdk_usart_transfer_callback_t callback,
                                    void *userData);


/*!
 * @brief Initializes a USART instance with user configuration structure and peripheral clock.
 *
 * This function configures the USART module with the user-defined settings. The user can configure the configuration
 * structure and also get the default configuration by using the USART_GetDefaultConfig() function.
 * Example below shows how to use this API to configure USART.
 * @code
 *  usart_config_t usartConfig;
 *  usartConfig.baudRate_Bps = 115200U;
 *  usartConfig.parityMode = kUSART_ParityDisabled;
 *  usartConfig.stopBitCount = kUSART_OneStopBit;
 *  USART_Init(USART1, &usartConfig, 20000000U);
 * @endcode
 *
 * @param base USART peripheral base address.
 * @param config Pointer to user-defined configuration structure.
 * @param srcClock_Hz USART clock source frequency in HZ.
 * @retval SDK_STATUS_USART_BaudrateNotSupport Baudrate is not support in current clock source.
 * @retval kStatus_InvalidArgument USART base address is not valid
 * @retval kStatus_Success Status USART initialize succeed
*/

sdk_status_t sdk_usart_init(sdk_usart_handle_t *handle, uint32_t clock_source);

/*!
 * @brief Deinitializes a USART instance.
 *
 * This function waits for TX complete, disables TX and RX, and disables the USART clock.
 *
 * @param base USART peripheral base address.
*/
sdk_status_t sdk_usart_deinit(sdk_usart_handle_t *handle);

size_t sdk_usart_poll_write_single_blocking(sdk_usart_handle_t *handle, uint8_t c);


size_t sdk_usart_poll_write_blocking(sdk_usart_handle_t *handle, const uint8_t *tx_data, size_t size);

size_t sdk_usart_poll_write_str_blocking(sdk_usart_handle_t *handle, const uint8_t *tx_data);
 
size_t sdk_usart_poll_read_blocking(sdk_usart_handle_t *handle, uint8_t *rx_data, const size_t size);

/*!
 * @brief USART IRQ handle function.
 *
 * This function handles the USART transmit and receive IRQ request.
 *
 * @param base USART peripheral base address.
 * @param handle USART handle pointer.
 */
void sdk_usart_handle_irq(sdk_usart_handle_t *handle);

void sdk_usart_start_read_ring_buffer(sdk_usart_handle_t *handle, uint8_t *ring_buffer, size_t ring_buffer_size);

sdk_status_t sdk_usart_write_non_blocking(sdk_usart_handle_t *handle, sdk_usart_transfer_t *xfer);

#endif //__SDK_USART_H__
