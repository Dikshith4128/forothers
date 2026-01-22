#ifndef     __SDK_COMMON_H__
#define     __SDK_COMMON_H__

#include    <stdbool.h>
#include    <assert.h>
#include    <stdint.h>

#include    "mcu.h"

#define sdk_assert(n) assert(n)

#define  NDEBUG

#ifdef  NDEBUG
#undef  sdk_assert
#define sdk_assert(n)
#endif  //NDEBUG

/*! @brief Construct a status code value from a group and code number. */
#define MAKE_STATUS(group, code) ((((group)*100) + (code)))

/*! @brief Construct the version number for drivers. */
#define MAKE_VERSION(major, minor, bugfix) (((major) << 16) | ((minor) << 8) | (bugfix))


/*! @brief Status group numbers. */
enum _status_groups
{
    SDK_STATUS_GROUP_GENERIC = 0,                 /*!< Group number for generic status codes. */
    SDK_STATUS_GROUP_FLASH = 1,                   /*!< Group number for FLASH status codes. */
    SDK_STATUS_GROUP_LPSPI = 4,                   /*!< Group number for LPSPI status codes. */
    SDK_STATUS_GROUP_DSPI = 6,                    /*!< Group number for DSPI status codes. */
    SDK_STATUS_GROUP_LPI2C = 9,                   /*!< Group number for LPI2C status codes. */
    SDK_STATUS_GROUP_UART = 10,                   /*!< Group number for UART status codes. */
    SDK_STATUS_GROUP_I2C = 11,                    /*!< Group number for UART status codes. */
    SDK_STATUS_GROUP_LPSCI = 12,                  /*!< Group number for LPSCI status codes. */
    SDK_STATUS_GROUP_LPUART = 13,                 /*!< Group number for LPUART status codes. */
    SDK_STATUS_GROUP_SPI = 14,                    /*!< Group number for SPI status code.*/
    SDK_STATUS_GROUP_XRDC = 15,                   /*!< Group number for XRDC status code.*/
    SDK_STATUS_GROUP_SEMA42 = 16,                 /*!< Group number for SEMA42 status code.*/
    SDK_STATUS_GROUP_SDHC = 17,                   /*!< Group number for SDHC status code */
    SDK_STATUS_GROUP_SDMMC = 18,                  /*!< Group number for SDMMC status code */
    SDK_STATUS_GROUP_SAI = 19,                    /*!< Group number for SAI status code */
    SDK_STATUS_GROUP_MCG = 20,                    /*!< Group number for MCG status codes. */
    SDK_STATUS_GROUP_SCG = 21,                    /*!< Group number for SCG status codes. */
    SDK_STATUS_GROUP_SDSPI = 22,                  /*!< Group number for SDSPI status codes. */
    SDK_STATUS_GROUP_FLASHIAP = 25,               /*!< Group number for FLASHIAP status codes */
    SDK_STATUS_GROUP_I2S = 27,                    /*!< Group number for I2S status codes */
    SDK_STATUS_GROUP_IUART = 28,                  /*!< Group number for IUART status codes */
    SDK_STATUS_GROUP_CSI = 29,                    /*!< Group number for CSI status codes */
    SDK_STATUS_GROUP_MIPI_DSI = 30,               /*!< Group number for MIPI DSI status codes */
    SDK_STATUS_GROUP_SDRAMC = 35,                 /*!< Group number for SDRAMC status codes. */
    SDK_STATUS_GROUP_POWER = 39,                  /*!< Group number for POWER status codes. */
    SDK_STATUS_GROUP_ENET = 40,                   /*!< Group number for ENET status codes. */
    SDK_STATUS_GROUP_PHY = 41,                    /*!< Group number for PHY status codes. */
    SDK_STATUS_GROUP_TRGMUX = 42,                 /*!< Group number for TRGMUX status codes. */
    SDK_STATUS_GROUP_SMARTCARD = 43,              /*!< Group number for SMARTCARD status codes. */
    SDK_STATUS_GROUP_LMEM = 44,                   /*!< Group number for LMEM status codes. */
    SDK_STATUS_GROUP_QSPI = 45,                   /*!< Group number for QSPI status codes. */
    SDK_STATUS_GROUP_DMA = 50,                    /*!< Group number for DMA status codes. */
    SDK_STATUS_GROUP_EDMA = 51,                   /*!< Group number for EDMA status codes. */
    SDK_STATUS_GROUP_DMAMGR = 52,                 /*!< Group number for DMAMGR status codes. */
    SDK_STATUS_GROUP_LTC = 54,                    /*!< Group number for LTC status codes. */
    SDK_STATUS_GROUP_STM_SPI = 56,                /*!< Group number for LPC_SPI status codes. */
    SDK_STATUS_GROUP_STM_USART = 57,              /*!< Group number for LPC_USART status codes. */
    SDK_STATUS_GROUP_DMIC = 58,                   /*!< Group number for DMIC status codes. */
    SDK_STATUS_GROUP_SDIF = 59,                   /*!< Group number for SDIF status codes.*/
    SDK_STATUS_GROUP_SPIFI = 60,                  /*!< Group number for SPIFI status codes. */
    SDK_STATUS_GROUP_OTP = 61,                    /*!< Group number for OTP status codes. */
    SDK_STATUS_GROUP_MCAN = 62,                   /*!< Group number for MCAN status codes. */
    SDK_STATUS_GROUP_CAAM = 63,                   /*!< Group number for CAAM status codes. */
    SDK_STATUS_GROUP_ECSPI = 64,                  /*!< Group number for ECSPI status codes. */
    SDK_STATUS_GROUP_USDHC = 65,                  /*!< Group number for USDHC status codes.*/
    SDK_STATUS_GROUP_STM_I2C = 66,                /*!< Group number for LPC_I2C status codes.*/
    SDK_STATUS_GROUP_DCP = 67,                    /*!< Group number for DCP status codes.*/
    SDK_STATUS_GROUP_MSCAN = 68,                  /*!< Group number for MSCAN status codes.*/
    SDK_STATUS_GROUP_ESAI = 69,                   /*!< Group number for ESAI status codes. */
    SDK_STATUS_GROUP_MMDC = 71,                   /*!< Group number for MMDC status codes. */
    SDK_STATUS_GROUP_PDM = 72,                    /*!< Group number for MIC status codes. */
    SDK_STATUS_GROUP_SDMA = 73,                   /*!< Group number for SDMA status codes. */
    SDK_STATUS_GROUP_ICS = 74,                    /*!< Group number for ICS status codes. */
    SDK_STATUS_GROUP_SPDIF = 75,                  /*!< Group number for SPDIF status codes. */
    SDK_STATUS_GROUP_STM_MINISPI = 76,            /*!< Group number for LPC_MINISPI status codes. */
    SDK_STATUS_GROUP_HASHCRYPT = 77,              /*!< Group number for Hashcrypt status codes */
    SDK_STATUS_GROUP_STM_SPI_SSP = 78,            /*!< Group number for LPC_SPI_SSP status codes. */
    SDK_STATUS_GROUP_STM_I2C_1 = 97,              /*!< Group number for LPC_I2C_1 status codes. */
    SDK_STATUS_GROUP_NOTIFIER = 98,               /*!< Group number for NOTIFIER status codes. */
    SDK_STATUS_GROUP_DebugConsole = 99,           /*!< Group number for debug console status codes. */
    SDK_STATUS_GROUP_SEMC = 100,                  /*!< Group number for SEMC status codes. */


    SDK_STATUS_GROUP_ApplicationRangeStart = 101, /*!< Starting number for application groups. */
    SDK_STATUS_GROUP_IAP = 102,                   /*!< Group number for IAP status codes */

    SDK_STATUS_GROUP_HAL_GPIO = 121,              /*!< Group number for HAL GPIO status codes. */
    SDK_STATUS_GROUP_HAL_UART = 122,              /*!< Group number for HAL UART status codes. */
    SDK_STATUS_GROUP_HAL_TIMER = 123,             /*!< Group number for HAL TIMER status codes. */
    SDK_STATUS_GROUP_HAL_SPI = 124,               /*!< Group number for HAL SPI status codes. */
    SDK_STATUS_GROUP_HAL_I2C = 125,               /*!< Group number for HAL I2C status codes. */
    SDK_STATUS_GROUP_HAL_FLASH = 126,             /*!< Group number for HAL FLASH status codes. */
    SDK_STATUS_GROUP_HAL_PWM = 127,               /*!< Group number for HAL PWM status codes. */
    SDK_STATUS_GROUP_HAL_RNG = 128,               /*!< Group number for HAL RNG status codes. */
    SDK_STATUS_GROUP_TIMERMANAGER = 135,          /*!< Group number for TiMER MANAGER status codes. */
    SDK_STATUS_GROUP_SERIALMANAGER = 136,         /*!< Group number for SERIAL MANAGER status codes. */
    SDK_STATUS_GROUP_LED = 137,                   /*!< Group number for LED status codes. */
    SDK_STATUS_GROUP_BUTTON = 138,                /*!< Group number for BUTTON status codes. */
    SDK_STATUS_GROUP_EXTERN_EEPROM = 139,         /*!< Group number for EXTERN EEPROM status codes. */
    SDK_STATUS_GROUP_SHELL = 140,                 /*!< Group number for SHELL status codes. */
    SDK_STATUS_GROUP_MEM_MANAGER = 141,           /*!< Group number for MEM MANAGER status codes. */
    SDK_STATUS_GROUP_LIST = 142,                  /*!< Group number for List status codes. */
    SDK_STATUS_GROUP_OSA = 143,                   /*!< Group number for OSA status codes. */
    SDK_STATUS_GROUP_COMMON_TASK = 144,           /*!< Group number for Common task status codes. */
    SDK_STATUS_GROUP_MSG = 145,                   /*!< Group number for messaging status codes. */
};

/*! @brief Generic status return codes. */
enum _generic_status
{
    SDK_STATUS_SUCCESS = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 0),
    SDK_STATUS_FAIL = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 1),
    SDK_STATUS_READONLY = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 2),
    SDK_STATUS_OUT_OF_RANGE = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 3),
    SDK_STATUS_INVALID_ARGUMENT = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 4),
    SDK_STATUS_TIMEOUT = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 5),
    SDK_STATUS_NO_TRANSFER_IN_PROGRESS = MAKE_STATUS(SDK_STATUS_GROUP_GENERIC, 6),
};


typedef int32_t sdk_status_t;


#endif      //__SDK_COMMON_H__
