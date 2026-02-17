#include <stdint.h>

void lcd_init(uint8_t lines, uint8_t columns);

void lcd_send(uint8_t data, int is_data);

void lcd_set_cursor(uint8_t line, uint8_t col);

void lcd_print(const char* s);
