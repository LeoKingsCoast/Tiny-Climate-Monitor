/***************************************************************************
 *
 * @file lcd.h
 * @brief Defines functions for 16x2 LCD Display usage with the Attiny202. The 
 * pins used for LCD control are fixed as 4 (SDA) and 5 (SCL). Most LCD Display
 * functions are not implemented due to the limited program memory of the 
 * Attiny202 and small scope of this project.
 *
 * @author Leonardo Costa
 * @date 2026-02-18
 *
 **************************************************************************/

#include <stdint.h>

/**
 * @brief Initialize the LCD Display for a given number of lines and columns
 */
void lcd_init(uint8_t lines, uint8_t columns);

/**
 * @brief Set the LCD cursor to a given line or column. Values out of range
 * are truncated.
 */
void lcd_set_cursor(uint8_t line, uint8_t col);

/**
 * @brief Print a null-terminated string to the LCD display
 */
void lcd_print(const char* s);

/**
 * @brief Clear the display
 */
void lcd_clear();
