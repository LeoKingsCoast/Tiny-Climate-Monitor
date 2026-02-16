/***************************************************************************
 *
 * @file main.c
 * @brief Control a Attiny202 microcontroller to read the temperature and
 * humidity from a DHT11 sensor and display it on an OLED display.
 *
 * This project references the datasheet in several places:
 * - https://www.microchip.com/en-us/product/ATTINY202
 *
 * The Attiny202 connections are as follows:
 *
 *              ╔═════════════╗
 *              ║°            ║ 
 *      Vcc(5V)	╣1(VDD) (Gnd)8╠ Gnd
 *   TxD(debug) ╣2(PA6) (PA3)7╠ GPIO(One-wire DHT11)
 *   RxD(debug) ╣3(PA7) (PA0)6╠ UPDI(programming)
 *    SDA(LCD)	╣4(PA1) (PA2)5╠ SCL(LCD)
 *              ║             ║
 *              ╚═════════════╝
 *
 * @author Leonardo Costa
 * @date 2025-07-25
 *
 **************************************************************************/

#include <float.h>
#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>

/*
* CPU Frequency: 16MHz. Default should be apparently 20MHz, not sure why my 
* device is set to 16, since I didn't alter the fuse. Relevant sections:
*
* - 6.10.4.3 Oscillator Configuration (OSCCFG fuse)
* - 10.5.2 Main Clock Control B (MCLKCTRLB)
*/
#define F_CPU 16000000UL
#include <util/delay.h>

#include "timer.h"
#include "dht11.h"
#include "lcd.h"

/**
 * @brief Disable the main clock prescaler
 */
inline void clock_setup() {
    // CLKCTRLB is protected, so we need to write to CPU_CCP (10.3.5)
    uint8_t bitset = CLKCTRL.MCLKCTRLB & ~CLKCTRL_PEN_bm;
    CPU_CCP = CCP_IOREG_gc;
    CLKCTRL.MCLKCTRLB = bitset;
}

int main() {
    clock_setup();
    lcd_init(2, 16);
    timer_init();
    dht11_init();

    // char usec[16];
    // char count[8];

    // int8_t temp = 0;
    // uint8_t hum = 0;
    // char temp_str[3];
    // char hum_str[3];

    sei();

    timer_enable();

    while (1) {
        lcd_set_cursor(1, 0);
        lcd_send(0x49, 1); // 0100'1000: Writes 'I'
        _delay_ms(1000);
        lcd_set_cursor(0, 0);
        lcd_send(0x48, 1); // 0100'1000: Writes 'H'
        _delay_ms(1000);
        lcd_set_cursor(1, 0);
        lcd_send(0x4A, 1); // 0100'1000: Writes 'I'
        _delay_ms(1000);
        lcd_set_cursor(0, 0);
        lcd_send(0x4B, 1); // 0100'1000: Writes 'H'
        _delay_ms(1000);
        lcd_set_cursor(1, 0);
        lcd_send(0x4C, 1); // 0100'1000: Writes 'I'
        _delay_ms(1000);
        lcd_set_cursor(0, 0);
        lcd_send(0x4D, 1); // 0100'1000: Writes 'H'
        _delay_ms(1000);

        // dht11_read_start();
        // while (dht11_get_state() == DHT11_RUNNING);
        // dht11_get_result(&temp, &hum);
        //
        // itoa(temp, temp_str, 10);
        // utoa(hum, hum_str, 10);
    }
    
    return 0;
}
