// Peripheral Clock
#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include <stdbool.h>

#define SCL_FREQ 800000UL
#define i2c_BAUD_RATE (((F_CPU / SCL_FREQ) - 10) / 2);

bool backlight = false;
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

// Prefix for PCF8574:  0x40
// Prefix for PCF8574A: 0x70
#define EXPANDER_ADDR 0x4E

void ioex_write(uint8_t data) {
    i2c_start(EXPANDER_ADDR);
    i2c_write(data);
    i2c_stop();
}

// -----------------------------------------------------------------------------
// LCD Display
// -----------------------------------------------------------------------------

// Send `byte` to the LCD in one go. Performs a delay of 40us after, sufficient 
// for most commands
static void lcd_send_single_byte(uint8_t byte) {
    const uint8_t ENABLE_BIT = (1 << 2);

    ioex_write(byte);

    // Send Enable Pulse of at least 450ns
    ioex_write(byte | ENABLE_BIT);
    _delay_us(1);
    ioex_write(byte & ~ENABLE_BIT);

    _delay_us(40); // Commands need a delay of 40us
}

// Sends a byte to the LCD in two sequences (see 4-bit operation on the datasheet)
// If `is_data` is false, the `byte` will be interpreted as a command, otherwise as data
static void lcd_send(uint8_t byte, bool is_data) {
    // Write in 4 bit mode:
    // 1st transfer: | D7 | D6 | D5 | D4 | B | E | RW | RS |
    // 2nd transfer: | D3 | D2 | D1 | D0 | B | E | RW | RS |

    uint8_t base_data = 0x00; // Sets (B,E,RW,RS) as (0,0,0,0)

    if (is_data) // Set RS if we want to interpret the byte as data
        base_data |= 0x01;

    if (backlight) // Set B if we want the backlight on
        base_data |= 0x08;

    const uint8_t data_high = (byte & 0xF0) | base_data;
    const uint8_t data_low = (byte << 4) | base_data;

    lcd_send_single_byte(data_high);
    lcd_send_single_byte(data_low); // delay done inside the send functions
}

void lcd_init(uint8_t lines, uint8_t columns) {
    n_lines = lines;
    n_cols = columns;

    i2c_init();

    // Data model: | DB7 | DB6 | DB5 | DB4 | B | E | RW | RS |
    // Initialization procedure for 4-bit interface following the datasheet

    _delay_ms(50); // Wait 40ms

    backlight = false;
    ioex_write(0x00); // Set to 0 at startup
    _delay_ms(1000);

    backlight = true;
    lcd_send_single_byte(0x30); // 00110000
    _delay_us(4500); // Wait 4.1ms
    lcd_send_single_byte(0x30); // 00110000
    _delay_us(4500); // Wait 4.1ms
    lcd_send_single_byte(0x30); // 00110000
    _delay_us(150);

    lcd_send_single_byte(0x20); // 00100000

    lcd_send(0x28, false); // 0010'1000: Sets 4-bit operation and selects 2 lines, and data font of 5x8 dots
    lcd_send(0x0C, false); // 0000'1110: Turns on the display, cursor on, cursor blinking off

    lcd_send(0x01, false); // 0000'0001: Clear the display
    _delay_us(2000);   // Clear takes a long time

    lcd_send(0x06, false); // 0000'0110: Sets cursor incrementation after each write

    lcd_send(0x02, false); // 0000'0010: Set cursor to position 0 (home)
    _delay_us(2000);   // Home command takes a long time
}

void lcd_set_cursor(uint8_t line, uint8_t col) {
    uint8_t line_addresses[] = {0x00, 0x40};
    if (line > n_lines)
        line = n_lines - 1;
    if (line < 0)
        line = 0;
    if (col < 0)
        col = 0;
    uint8_t ddram_address = line_addresses[line] + col;

    // 1xxx'xxxx: Sets DDRAM Address
    lcd_send(0x80 | ddram_address, false);
}

void lcd_print(const char* s) {
    while(*s != '\0')
        lcd_send(*s++, true);
}

void lcd_clear() {
    lcd_send(0x01, false); // 0000'0001: Clear the display
    _delay_us(2000);   // Clear takes a long time
}
