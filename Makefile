BIN := wstation
MCU := attiny202
PROG_PORT := /dev/ttyUSB0

SOURCES := main.c uart.c
BUILD_DIR := build

CC := avr-gcc
CFLAGS := -mmcu=$(MCU) -Wall -Werror -O1

HEX := $(BUILD_DIR)/$(BIN).hex
OUT := $(BUILD_DIR)/$(BIN).out

all: $(BUILD_DIR) $(HEX)

flash: $(BUILD_DIR) $(HEX)
	avrdude -p t202 -c jtag2updi -P $(PROG_PORT) -U flash:w:$(HEX):i

$(HEX): $(OUT)
	avr-objcopy -O ihex -j .text -j .data $(OUT) $(HEX)

$(OUT): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(OUT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
