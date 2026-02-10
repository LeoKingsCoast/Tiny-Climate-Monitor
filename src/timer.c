/***************************************************************************
 *
 * @file timer.c
 * @brief Defines functions for timer usage with the Attiny202.
 *
 * @author Leonardo Costa
 * @date 2025-09-14
 *
 **************************************************************************/

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

static uint32_t msec = 0;

void timer_init() {
    // Peripheral Clock is 16MHz, so this gives us a capture every 1ms
    TCB0_CCMP = 16000;

    TCB0_CTRLA &= ~TCB_CLKSEL_gm;
    TCB0_CTRLA |= TCB_CLKSEL_CLKDIV1_gc;

    TCB0_EVCTRL |= TCB_CAPTEI_bm;

    TCB0_INTFLAGS |= TCB_CAPT_bm;
    TCB0_INTCTRL |= TCB_CAPT_bm;
}

void timer_enable() {
    TCB0_CTRLA |= TCB_ENABLE_bm;
}

void timer_disable() {
    TCB0_CTRLA &= ~TCB_ENABLE_bm;
}

void timer_reset() {
    msec = 0;
    TCB0_CNT = 0;
}

uint16_t timer_get_value() {
    return (uint16_t) TCB0_CNT;
}

uint32_t timer_millis() {
    return msec;
}

// uint32_t timer_usec() {
//     return (TCB0_CNT / 16) + 1000 * msec;
// }

uint32_t timer_get_and_reset_usec() {
    // Peripheral Clock is 16MHz, so each count is 1/16 us
    uint32_t value = (TCB0_CNT / 16) + 1000 * msec;
    msec = 0;
    TCB0_CNT = 0;

    return value;
}

ISR(TCB0_INT_vect) {
    msec += 1;
    TCB0_INTFLAGS |= TCB_CAPT_bm;
}
