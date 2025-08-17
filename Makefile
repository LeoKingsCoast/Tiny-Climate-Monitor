BIN := wstation
MCU := attiny202

SOURCES := main.c uart.c
BUILD_DIR := build

CC := avr-gcc
CFLAGS := -mmcu=$(MCU) -Wall -O1

HEX := $(BUILD_DIR)/$(BIN).hex
OUT := $(BUILD_DIR)/$(BIN).out

ifndef TTY
  $(error TTY flashing device not provided. 'make TTY=/dev/ttyUSBn')
endif

all: $(BUILD_DIR) $(HEX)


flash: $(BUILD_DIR) $(HEX)
	@echo "Flashing device on $(TTY)"
	avrdude -p t202 -c jtag2updi -P $(TTY) -U flash:w:$(HEX):i

$(HEX): $(OUT)
	avr-objcopy -O ihex -j .text -j .rodata -j .data $(OUT) $(HEX)

$(OUT): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(OUT)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
