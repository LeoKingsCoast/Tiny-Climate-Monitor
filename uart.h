#include <stdint.h>

void uart_init(uint32_t f_clk_per, uint32_t baud_rate);

void uart_send_c(uint8_t ch);

uint8_t uart_read_c();
