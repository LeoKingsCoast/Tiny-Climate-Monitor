/***************************************************************************
 *
 * @file uart.h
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

/**
 * @brief Initiate UART peripheral
 */
void uart_init(uint32_t f_clk_per, uint32_t baud_rate);

/**
 * @brief Send a single character on the UART bus
 */
void uart_send_c(char ch);

/**
 * @brief Send a string of len characters through the serial interface. Stops
 *        on the len'th character or on the null character
 */
void uart_send_n(const char *buff, uint16_t len);

/**
 * @brief Read a single character on the UART bus. If there's no character to
 *        be read, will return '\0'
 */
char uart_read_c();
