#include <stdint.h>

/**
 * @brief Configures the timer to count until TOP=16000 (1ms). The count will
 * not start until timer_enable() is called. The milliseconds increase on every 
 * CAPT event, and can be read via timer_millis().
 */
void timer_init();

void timer_enable();
void timer_disable();

/**
 * @brief Resets the timer count and the milliseconds count
 */
void timer_reset();

/**
 * @return The current timer count (the TCB0_CNT register value)
 */
uint16_t timer_get_value();

uint32_t timer_millis();
// uint32_t timer_usec();

/**
 * @brief Read the current time in microseconds and reset the counter immediately
 *
 * @return Current time in microseconds
 */
uint32_t timer_get_and_reset_usec();

