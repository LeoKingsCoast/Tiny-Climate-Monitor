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

#define TX_BUFFER_SIZE 64

static char tx_buffer[TX_BUFFER_SIZE];
static uint8_t tx_head = 0, tx_tail = 0;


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

    USART0_CTRLA |= (1 << 6); // Enable transmit complete interrupt
    USART0_CTRLA |= (1 << 7); // Enable transmit complete interrupt

    sei();
}

void uart_send_c(char ch) {
    // Read DREIF bit
    while(!(USART0_STATUS & (1 << 5))) {} // Wait for data register to empty 
    USART0_TXDATAL = ch;
}

void uart_send_n(const char *buff, uint16_t len) {
    char ch;
    for (uint8_t i = 0; i < len; i++) {
        char next = tx_head + 1;
        if (next >= TX_BUFFER_SIZE)
            next = 0;

        if (next == tx_tail)
            return;

        ch = buff[i];
        tx_buffer[tx_head] = ch;
        tx_head = next;

        if (!ch)
            break;
    }

    uart_send_c(0);
}

char uart_read_c() {
    // Read DREIF bit
    char ch = '\0';
    if (USART0_STATUS & (1 << 7)) { // Unread data in receive buffer
        ch = USART0_RXDATAL;
    }
    return ch;
}

ISR(USART0_TXC_vect) {
    if (tx_tail != tx_head) { // (DREIF) Check if data register is empty
        uart_send_c(tx_buffer[tx_tail++]);
        if (tx_tail >= TX_BUFFER_SIZE)
            tx_tail = 0;
    }
    USART0_STATUS |= (1 << 6); // clear TXCIF flag
}

ISR(USART0_RXC_vect) {
    char ch = uart_read_c();
    uart_send_c(ch);
}
