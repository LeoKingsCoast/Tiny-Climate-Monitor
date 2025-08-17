#include <stdint.h>

/**
 * @brief Initiate UART peripheral
 */
void uart_init(uint32_t f_clk_per, uint32_t baud_rate);

void uart_send_c(char ch);

/**
 * @brief Send a string of len characters through the serial interface. Stops
 * on the len'th character or on the null character
 */
void uart_send_n(const char *buff, uint16_t len);


char uart_read_c();
