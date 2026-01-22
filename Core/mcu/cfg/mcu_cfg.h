#ifndef __MCU_CONF_H__
#define __MCU_CONF_H__

#ifdef __cplusplus
 extern "C" {
#endif

#define MCU_CFG_LL_MODULE_ENABLED
//#define MCU_CFG_HAL_MODULE_ENABLED

#ifdef MCU_CFG_LL_MODULE_ENABLED
 #include "mcu_ll.h"
#endif /* MCU_CFG_LL_MODULE_ENABLED */

#ifdef MCU_CFG_HAL_MODULE_ENABLED
 #include "mcu_hal.h"
#endif /* MCU_CFG_HAL_MODULE_ENABLED */


#ifdef __cplusplus
}
#endif

#endif /* __MCU_CONF_H__ */



