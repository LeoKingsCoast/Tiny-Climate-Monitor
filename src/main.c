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
#include <stdlib.h>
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

    Dht11Result result = DHT11_IDLE;
    int8_t temp = 0;
    uint8_t hum = 0;
    char temp_str[3];
    char hum_str[3];

    sei();

    timer_enable();


    lcd_set_cursor(0, 0);
    lcd_print("Environment");
    lcd_set_cursor(1, 0);
    lcd_print("Monitor");

    _delay_ms(2000);
    lcd_clear();
    _delay_ms(1000);

    while (1) {
        dht11_read_start();
        while (dht11_get_state() == DHT11_RUNNING);
        result = dht11_get_result(&temp, &hum);

        itoa(temp, temp_str, 10);
        utoa(hum, hum_str, 10);

        lcd_set_cursor(0, 0);
        lcd_print("Temp: ");
        lcd_print(temp_str);
        lcd_print("\xDF""C"); // 0xDF on the LCD prints a character that looks like 'º'
        lcd_set_cursor(1, 0);
        lcd_print("Hum:  ");
        lcd_print(hum_str);
        lcd_print(" %");

        if (result == DHT11_FAIL) {
            lcd_set_cursor(1, 13);
            lcd_print("!!!");
        }
        _delay_ms(10000);
    }
    
    return 0;
}
