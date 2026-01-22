######################################
# Compiler & Tools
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

-include Core/mcu/makefile.include

######################################
# Includes
######################################
C_INCLUDES = \
  -I$(CORE)/Inc \
  -I$(DRIVERS)/STM32G0xx_HAL_Driver/Inc \
  -I$(DRIVERS)/STM32G0xx_HAL_Driver/Inc/Legacy \
  -I$(DRIVERS)/CMSIS/Device/ST/STM32G0xx/Include \
  -I$(DRIVERS)/CMSIS/Core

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

######################################
# Build Rules
######################################
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(C_SOURCES:.c=.o))) \
          $(addprefix $(OBJDIR)/,$(notdir $(ASM_SOURCES:.s=.o)))

all: $(BUILD)/$(TARGET).elf
	@echo "✅ Build complete"
	@$(MAKE) usage

# Link + Generate HEX/BIN
$(BUILD)/$(TARGET).elf: $(OBJECTS)
	@echo "🔗 Linking..."
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(OBJCOPY) -O ihex $@ $(BUILD)/$(TARGET).hex
	$(OBJCOPY) -O binary $@ $(BUILD)/$(TARGET).bin
	$(SIZE) $@

# Print memory usage
usage: $(BUILD)/$(TARGET).elf
	@echo "📊 Memory Usage:"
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
	@echo "🚀 Flashing device..."
	$(FLASH_TOOL) write $< $(MCU_ADDR)

# Compile C sources from Core
$(OBJDIR)/%.o: $(CORE)/Src/%.c | $(OBJDIR)
	@echo "⚙️ Compiling $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C sources from LL driver
$(OBJDIR)/%.o: $(DRIVERS)/STM32G0xx_HAL_Driver/Src/%.c | $(OBJDIR)
	@echo "⚙️ Compiling $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble startup files
$(OBJDIR)/%.o: $(STARTUP)/%.s | $(OBJDIR)
	@echo "⚙️ Assembling $<"
	$(CC) $(ASFLAGS) -c $< -o $@

# Create obj directory if not exists
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Clean build directory
clean:
	rm -rf $(BUILD)
	@echo "🧹 Clean complete"
	@echo "$(MCU_SRC)"
	@echo "🧹 Clean complete"

.PHONY: all clean usage flash

