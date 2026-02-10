BIN := wstation
MCU := attiny202

SOURCES := main.c uart.c timer.c dht11.c
BUILD_DIR := build
SOURCE_DIR := src

CC := avr-gcc
CFLAGS := -mmcu=$(MCU) -Wall -O1

HEX := $(BUILD_DIR)/$(BIN).hex
OUT := $(BUILD_DIR)/$(BIN).out

SRC_PATHS := $(addprefix $(SOURCE_DIR)/, $(SOURCES))

all: $(BUILD_DIR) $(HEX)

flash: $(BUILD_DIR) $(HEX)
	@if [ -z "$(TTY)" ]; then \
	    echo "Error: TTY flashing device not provided. 'make flash TTY=/dev/ttyUSBn'"; \
	else \
	    @echo "Flashing device on $(TTY)"; \
	    avrdude -p t202 -c jtag2updi -P $(TTY) -U flash:w:$(HEX):i; \
	fi

$(HEX): $(OUT)
	avr-objcopy -O ihex -j .text -j .rodata -j .data $(OUT) $(HEX)

$(OUT): $(SRC_PATHS)
	$(CC) $(CFLAGS) $(SRC_PATHS) -o $(OUT)
	avr-size $(OUT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
