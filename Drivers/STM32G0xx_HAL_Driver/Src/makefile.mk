# makefile.mk — select STM32G0xx drivers

# Directory containing this makefile
DRIVER_DIR := $(dir $(lastword $(MAKEFILE_LIST)))

# List all HAL and LL source files
HAL_SRC := $(notdir $(wildcard $(DRIVER_DIR)/stm32g0xx_hal*.c))
LL_SRC  := $(notdir $(wildcard $(DRIVER_DIR)/stm32g0xx_ll*.c))

# Pick which driver set to use
ifeq ($(HAL),1)
    DRIVER_SRC := $(HAL_SRC)
    CFLAGS     += -DUSE_HAL_DRIVER
else ifeq ($(LL),1)
    DRIVER_SRC := $(LL_SRC)
    CFLAGS     += -DUSE_LL_DRIVER
else
    DRIVER_SRC := $(LL_SRC)
    CFLAGS     += -DUSE_LL_DRIVER
endif


