######################################
# Toolchain
######################################
CC      = arm-none-eabi-gcc
AS      = arm-none-eabi-as
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

######################################
# Project Name
######################################
TARGET = stm32nucleo_g0b1re

######################################
# Paths
######################################
CORE    = Core
DRIVERS = Drivers
STARTUP = $(CORE)/Startup
BUILD   = gcc/Build
OBJDIR  = $(BUILD)/obj

######################################
# Sources (auto collect)
######################################
# Compile only LL drivers (not HAL)
C_SOURCES := $(wildcard $(CORE)/Src/*.c) \
             $(wildcard $(DRIVERS)/STM32G0xx_HAL_Driver/Src/*_ll_*.c)

# Optional: exclude HAL MSP init file (not needed for LL)
C_SOURCES := $(filter-out $(CORE)/Src/stm32g0xx_hal_msp.c,$(C_SOURCES))

# Startup assembly file
ASM_SOURCES := $(wildcard $(STARTUP)/*.s)

######################################
# MCU Module Integration
######################################
MCU_DIR     = $(CORE)/mcu
MCU_INC_DIR = $(MCU_DIR)/inc
MCU_SRC_DIR = $(MCU_DIR)/src
MCU_CFG_DIR = $(MCU_DIR)/cfg

# MCU sources
C_SOURCES += $(wildcard $(MCU_SRC_DIR)/*.c)

######################################
# BSP Module Integration
######################################
BSP_DIR     = $(CORE)/bsp
BSP_INC_DIR = $(BSP_DIR)/inc
BSP_SRC_DIR = $(BSP_DIR)/src
BSP_CFG_DIR = $(BSP_DIR)/cfg

# BSP sources
C_SOURCES += $(wildcard $(BSP_SRC_DIR)/*.c)

######################################
# SDK Module Integration
######################################
SDK_DIR     = $(CORE)/sdk
SDK_INC_DIR = $(SDK_DIR)/inc
SDK_SRC_DIR = $(SDK_DIR)/src
SDK_CFG_DIR = $(SDK_DIR)/cfg

# SDK sources
C_SOURCES += $(wildcard $(SDK_SRC_DIR)/*.c)

######################################
# USART Module Integration
######################################
USART_DIR     = $(CORE)/usart
USART_INC_DIR = $(USART_DIR)/inc
USART_SRC_DIR = $(USART_DIR)/src
USART_CFG_DIR = $(USART_DIR)/cfg

# USART sources
C_SOURCES += $(wildcard $(USART_SRC_DIR)/*.c)


# MCU include paths
C_INCLUDES = \
  -I$(CORE)/Inc \
  -I$(DRIVERS)/STM32G0xx_HAL_Driver/Inc \
  -I$(DRIVERS)/STM32G0xx_HAL_Driver/Inc/Legacy \
  -I$(DRIVERS)/CMSIS/Device/ST/STM32G0xx/Include \
  -I$(DRIVERS)/CMSIS/Core \
  -I$(MCU_INC_DIR) \
  -I$(MCU_CFG_DIR) \
  -I$(BSP_INC_DIR) \
  -I$(BSP_CFG_DIR) \
  -I$(SDK_INC_DIR) \
  -I$(SDK_CFG_DIR) \
  -I$(USART_INC_DIR) 

######################################
# Flags
######################################
CPU = -mcpu=cortex-m0plus -mthumb -specs=nosys.specs -specs=nano.specs -ggdb -mlittle-endian -march=armv6s-m -mtune=cortex-m0

# Compiler flags
CFLAGS = $(CPU) -Wall -Os -g -std=c99 \
         -lc -Wcast-align -u _printf_float -Wno-overlength-strings -lm \
         -ffunction-sections -fdata-sections \
         -fno-common \
         -flto -mfloat-abi=soft \
         $(C_INCLUDES) \
         -DSTM32G0B1xx \
         -DUSE_FULL_LL_DRIVER

ASFLAGS  = $(CPU) -g

# Linker flags
LDFLAGS = $(CPU) -TSTM32G0B1RE.ld \
          -Wl,--gc-sections \
          -Wl,-Map=$(BUILD)/$(TARGET).map,--cref

######################################
# STM32 Flashing Tool
######################################
FLASH_TOOL = st-flash
MCU_ADDR   = 0x08000000
READ       = read
######################################
# Build Rules
######################################
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(C_SOURCES:.c=.o))) \
          $(addprefix $(OBJDIR)/,$(notdir $(ASM_SOURCES:.s=.o)))

all: $(BUILD)/$(TARGET).elf
	@echo "Build complete"
	@$(MAKE) usage

# Link + Generate HEX/BIN
$(BUILD)/$(TARGET).elf: $(OBJECTS)
	@echo "Linking..."
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(OBJCOPY) -O ihex $@ $(BUILD)/$(TARGET).hex
	$(OBJCOPY) -O binary $@ $(BUILD)/$(TARGET).bin
	$(SIZE) $@

# Print memory usage
usage: $(BUILD)/$(TARGET).elf
	@echo " Memory Usage:"
	@$(SIZE) $< | awk 'NR==2 { \
		flash_used = $$1 + $$2; \
		ram_used = $$2 + $$3; \
		flash_total = 512*1024; \
		ram_total = 144*1024; \
		flash_pct = flash_used / flash_total * 100; \
		ram_pct = ram_used / ram_total * 100; \
		printf "Flash used: %d / %d bytes (%.2f%%)\n", flash_used, flash_total, flash_pct; \
		printf "RAM used : %d / %d bytes (%.2f%%)\n", ram_used, ram_total, ram_pct; \
	}'

# Flash the device
flash: $(BUILD)/$(TARGET).bin
	@echo "Flashing device..."
	@start_time=$$(date +%s%3N); \
	$(FLASH_TOOL) write $< $(MCU_ADDR); \
	end_time=$$(date +%s%3N); \
	elapsed_time=$$((end_time - start_time)); \
	echo "Flash completed in $${elapsed_time} milliseconds."; \
	sleep 0.2; \
	$(FLASH_TOOL) reset;     \
	echo "_______________ RESET-COMPLETE ________________" 

# Compile C sources from Core
$(OBJDIR)/%.o: $(CORE)/Src/%.c | $(OBJDIR)
	@echo "Compiling $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C sources from LL driver
$(OBJDIR)/%.o: $(DRIVERS)/STM32G0xx_HAL_Driver/Src/%.c | $(OBJDIR)
	@echo "Compiling $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C sources from MCU folder
$(OBJDIR)/%.o: $(MCU_SRC_DIR)/%.c | $(OBJDIR)
	@echo "Compiling MCU $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C sources from BSP folder
$(OBJDIR)/%.o: $(BSP_SRC_DIR)/%.c | $(OBJDIR)
	@echo "Compiling BSP $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C sources from SDK folder
$(OBJDIR)/%.o: $(SDK_SRC_DIR)/%.c | $(OBJDIR)
	@echo "Compiling SDK $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C sources from USART folder
$(OBJDIR)/%.o: $(USART_SRC_DIR)/%.c | $(OBJDIR)
	@echo "Compiling USART $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble startup files
$(OBJDIR)/%.o: $(STARTUP)/%.s | $(OBJDIR)
	@echo "Assembling $<"
	$(CC) $(ASFLAGS) -c $< -o $@

# Create obj directory if not exists
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Clean build directory
clean:
	rm -rf $(BUILD)
	@echo "Clean complete"

.PHONY: all clean usage flash

