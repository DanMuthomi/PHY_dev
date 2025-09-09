# Project settings
PROJECT_NAME = blink_led
BUILD_DIR    = build

# Toolchain
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE    = arm-none-eabi-size

# Directories
SDK_ROOT   = ../PHY62XX_SDK_3.1.1
SRC_MAIN   = src/main.c
SDK_GPIO   = $(SDK_ROOT)/components/driver/gpio/gpio.c
SDK_CLOCK  = $(SDK_ROOT)/components/driver/clock/clock.c

# Objects (we compile SDK C sources explicitly to ensure their code is linked)
OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/gpio.o \
          $(BUILD_DIR)/clock.o

# Compiler flags
CFLAGS  = -mcpu=cortex-m0 -mthumb -Os -g
CFLAGS += -Wall -Wextra -std=c99
CFLAGS += -ffunction-sections -fdata-sections

# Include paths (explicit, matching SDK layout you provided)
CFLAGS += -Iinc
CFLAGS += -I$(SDK_ROOT)/components/inc
CFLAGS += -I$(SDK_ROOT)/components
CFLAGS += -I$(SDK_ROOT)/components/common
CFLAGS += -I$(SDK_ROOT)/components/arch/cm0
CFLAGS += -I$(SDK_ROOT)/components/driver
CFLAGS += -I$(SDK_ROOT)/components/driver/include
CFLAGS += -I$(SDK_ROOT)/components/driver/gpio
CFLAGS += -I$(SDK_ROOT)/components/driver/clock
CFLAGS += -I$(SDK_ROOT)/components/driver/pwrmgr
CFLAGS += -I$(SDK_ROOT)/components/ble/include
CFLAGS += -I$(SDK_ROOT)/platform/include

# Linker flags
LDFLAGS  = -mcpu=cortex-m0 -mthumb
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -specs=nosys.specs

# Default target
all: $(BUILD_DIR)/$(PROJECT_NAME).elf \
     $(BUILD_DIR)/$(PROJECT_NAME).hex \
     $(BUILD_DIR)/$(PROJECT_NAME).bin

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile project sources
$(BUILD_DIR)/main.o: $(SRC_MAIN) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile SDK sources explicitly (create simple object names)
$(BUILD_DIR)/gpio.o: $(SDK_GPIO) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/clock.o: $(SDK_CLOCK) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Link
$(BUILD_DIR)/$(PROJECT_NAME).elf: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ -o $@
	$(SIZE) $@

# Create hex file
$(BUILD_DIR)/$(PROJECT_NAME).hex: $(BUILD_DIR)/$(PROJECT_NAME).elf
	$(OBJCOPY) -O ihex $< $@

# Create binary file
$(BUILD_DIR)/$(PROJECT_NAME).bin: $(BUILD_DIR)/$(PROJECT_NAME).elf
	$(OBJCOPY) -O binary $< $@

# Clean
clean:
	rm -rf $(BUILD_DIR)

# Flash (adjust port if needed)
flash: $(BUILD_DIR)/$(PROJECT_NAME).bin
	python3 ../PHY62x2-master/Utils/rdwr_phy62x2.py --port /dev/ttyUSB0 --baud 500000 --erase wf 0 $<
	    
.PHONY: all clean flash
