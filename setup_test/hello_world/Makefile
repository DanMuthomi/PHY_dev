# PHY6222 Makefile template
PROJECT_NAME = hello_world
BUILD_DIR = build

# Toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Compiler flags for Cortex-M0
CFLAGS = -mcpu=cortex-m0 -mthumb -Os -g
CFLAGS += -Wall -Wextra -std=c99
CFLAGS += -ffunction-sections -fdata-sections

# Linker flags
LDFLAGS = -mcpu=cortex-m0 -mthumb
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -specs=nosys.specs

# Sources
SOURCES = src/main.c

# Objects
OBJECTS = $(SOURCES:src/%.c=$(BUILD_DIR)/%.o)

# Default target
all: $(BUILD_DIR)/$(PROJECT_NAME).elf $(BUILD_DIR)/$(PROJECT_NAME).hex $(BUILD_DIR)/$(PROJECT_NAME).bin

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile source files
$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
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

# Flash using pvvx tools (adjust port as needed)
flash: $(BUILD_DIR)/$(PROJECT_NAME).bin
	python3 ../PHY62x2-master/Utils/rdwr_phy62x2.py --port /dev/ttyUSB0 --baud 500000 --erase wf 0 $

.PHONY: all clean flash