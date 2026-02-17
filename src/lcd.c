// Peripheral Clock
#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <ctype.h>

#define SCL_FREQ 800000UL
#define i2c_BAUD_RATE (((F_CPU / SCL_FREQ) - 10) / 2);

uint8_t backlight = 0;
uint8_t n_lines = 0;
uint8_t n_cols = 0;

void i2c_init() {
    TWI0_MBAUD = i2c_BAUD_RATE;
    TWI0_MCTRLA |= TWI_ENABLE_bm;

    // Force bus into idle state
    TWI0_MSTATUS &= ~TWI_BUSSTATE_gm;
    TWI0_MSTATUS |= TWI_BUSSTATE_0_bm;
}

void i2c_start(uint8_t addr) {
    TWI0_MADDR = addr;
}

void i2c_write(uint8_t data) {
    while (~TWI0_MSTATUS & TWI_WIF_bm);
    TWI0_MDATA = data;
}

void i2c_stop() {
    while (~TWI0_MSTATUS & TWI_WIF_bm);
    TWI0_MCTRLB |= TWI_MCMD_STOP_gc;
}

// -----------------------------------------------------------------------------
// GPIO Expander - PCF8574
// -----------------------------------------------------------------------------

// For PCF8574:  0x40
// For PCF8574A: 0x70
#define EXPANDER_ADDR 0x4E

void ioex_write(uint8_t data) {
    i2c_start(EXPANDER_ADDR);
    if (backlight)
        i2c_write(data | 0x08);
    else
        i2c_write(data);
    i2c_stop();
}

// -----------------------------------------------------------------------------
// LCD Display
// -----------------------------------------------------------------------------

enum lcd_instruction {
    DISPLAY_CLEAR = 0x01,
    DISPLAY_RETURN_HOME = 0x02,
};

static void lcd_send_4bits(uint8_t data) {
    const uint8_t ENABLE_BIT = (1 << 2);

    ioex_write(data);
    ioex_write(data | ENABLE_BIT);
    _delay_us(1); // Enable pulse of at least 450ns
    ioex_write(data & ~ENABLE_BIT);
    _delay_us(40); // Commands need a delay of 40us
}

void lcd_send(uint8_t data, int is_data) {
    // Write in 4 bit mode:
    // 1st transfer: | D7 | D6 | D5 | D4 | - | E | RW | RS |
    // 2nd transfer: | D3 | D2 | D1 | D0 | - | E | RW | RS |

    uint8_t base_data = 0x00; // Sets (E,RW,RS) as (0,0,0)
    if (is_data)
        base_data |= 0x01;

    const uint8_t data_high = (data & 0xF0) | base_data;
    const uint8_t data_low = (data << 4) | base_data;

    lcd_send_4bits(data_high);
    lcd_send_4bits(data_low); // delay done inside the send functions
}

// 0x08 : 00001000

void lcd_init(uint8_t lines, uint8_t columns) {
    n_lines = lines;
    n_cols = columns;

    i2c_init();

    // Data model: | DB7 | DB6 | DB5 | DB4 | B | E | RW | RS |
    // Initialization procedure for 4-bit interface

    _delay_ms(50); // Wait 40ms

    backlight = 0;
    ioex_write(0x00); // Set to 0 at startup
    _delay_ms(1000);

    backlight = 1;
    lcd_send_4bits(0x30); // 00110000
    _delay_us(4500); // Wait 4.1ms
    lcd_send_4bits(0x30); // 00110000
    _delay_us(4500); // Wait 4.1ms
    lcd_send_4bits(0x30); // 00110000
    _delay_us(150);

    lcd_send_4bits(0x20); // 00100000

    lcd_send(0x28, 0); // 0010'1000: Sets 4-bit operation and selects 2 lines, and data font of 5x8 dots
    lcd_send(0x0C, 0); // 0000'1110: Turns on the display, cursor on, cursor blinking off

    lcd_send(0x01, 0); // 0000'0001: Clear the display
    _delay_us(2000);   // Clear takes a long time

    lcd_send(0x06, 0); // 0000'0110: Sets cursor incrementation after each write

    lcd_send(0x02, 0); // 0000'0010: Set cursor to position 0 (home)
    _delay_us(2000);   // Home command takes a long time
}

void lcd_set_cursor(uint8_t line, uint8_t col) {
    uint8_t line_addresses[] = {0x00, 0x40};
    if (line > n_lines)
        line = n_lines - 1;
    uint8_t ddram_address = line_addresses[line] + col;

    // 1xxx'xxxx: Sets DDRAM Address
    lcd_send(0x80 | ddram_address, 0);
}

void lcd_print(const char* s) {
    while(*s != '\0')
        lcd_send(*s++, 1);
}
