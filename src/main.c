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
 *              ╔═══════════╗
 *              ║°          ║ 
 *      Vcc(5V)	╣(VDD) (Gnd)╠ Gnd
 *   TxD(debug) ╣(PA6) (PA3)╠ GPIO(One-wire DHT11)
 *   RxD(debug) ╣(PA7) (PA0)╠ UPDI(programming)
 *    SDA(OLED)	╣(PA1) (PA2)╠ SCL(OLED)
 *              ║           ║
 *              ╚═══════════╝
 *
 * @author Leonardo Costa
 * @date 2025-07-25
 *
 **************************************************************************/

#include "uart.h"
#include "timer.h"

#include <float.h>
#include <stdint.h>
#include <string.h>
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

void clock_setup();

int main() {
    clock_setup();
    uart_init(F_CPU, 9600);
    timer_init();

    char usec[16];
    char count[8];

    sei();

    timer_enable();
    while (1) {
        ultoa(timer_get_and_reset_usec(), usec, 10);
        utoa(timer_get_value(), count, 10);

        uart_send_n("microseconds: ", 15);
        uart_send_n(usec, 15);
        uart_send_n("\n\r", 15);
        uart_send_n("count: ", 15);
        uart_send_n(count, 15);
        uart_send_n("\n\r", 15);

        _delay_ms(1000);
    }
    
    return 0;
}

/**
 * @brief Disable the main clock prescaler
 */
void clock_setup() {
    // CLKCTRLB is protected, so we need to write to CPU_CCP (10.3.5)
    uint8_t bitset = CLKCTRL.MCLKCTRLB & ~CLKCTRL_PEN_bm;
    CPU_CCP = CCP_IOREG_gc;
    CLKCTRL.MCLKCTRLB = bitset;
}
