/***************************************************************************
 *
 * @file uart.c
 * @brief Defines functions for UART usage with the Attiny202.
 *
 * The UART pins for the Attiny202 are fixed at:
 *
 * - PA6 (pin 2): TxD
 * - PA7 (pin 3): RxD
 *
 * @author Leonardo Costa
 * @date 2025-07-25
 *
 **************************************************************************/

#include <stdint.h>

#include <avr/io.h>
#include <avr/interrupt.h>

void uart_init(uint32_t f_clk_per, uint32_t baud_rate) {
    // interrupts must be disabled during USART initialization (23.3.1)
    cli();

    // Calculation done according to section 23.3.2.2.1 (check table 23-1)
    uint16_t baud_reg_value = (uint16_t) (64 * f_clk_per / (16UL * baud_rate));
    USART0_BAUDH = (uint8_t) (baud_reg_value >> 8);
    USART0_BAUDL = (uint8_t) baud_reg_value;

    // 0b00000011 (Asynchronous, Parity bit disabled, 1 stop bit, 8 bit characters)
    USART0_CTRLC = 0x3;

    // Set TxD and RxD pins as output and input
    PORTA.DIR |= (1 << 6);
    PORTA.DIR &= ~(1 << 7);

    USART0_CTRLB |= 
        (1 << 7) |  // RXEN: enable rx
        (1 << 6);   // TXEN: enable tx

    // RXMODE: Needs to be 0x00 (normal speed), since we're using asynchronous
    USART0_CTRLB = ~(0x00 << 1);

    sei();
}

void uart_send_c(uint8_t ch) {
    // Read DREIF bit
    while(!(USART0_STATUS & (1 << 5))) {} // Wait for data register to empty 
    USART0_TXDATAL = ch;
}

uint8_t uart_read_c() {
    // Read DREIF bit
    uint8_t ch = '\0';
    if (USART0_STATUS & (1 << 7)) { // Unread data in receive buffer
        ch = USART0_RXDATAL;
    }
    return ch;
}
