#include "dht11.h"
#include "timer.h"

#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include <stdint.h>

static Dht11Result result = DHT11_IDLE;
static int8_t temperature = 0;
static int8_t humidity = 0;

/*
* DHT11 sends 40 bits of data (8 hum integer, 8 hum decimal, 8 temp integer, 
* 8 temp decimal, 8 checksum)
*/
#define DHT_MAX_DATA_BITS 40

// DHT11 data pulses shorter than this will be considered 0, longer will be 1
#define DHT_DATA_TIME_THRESHOLD_US 50

typedef enum {
    // First, the MCU pulls down for 18ms and then up. MCU: L~~~~~H (≈80us)
    DHT_ST_WAIT_ACK,      // MCU:  H~~~~~L (≈80us)     -> wait for sensor response
    DHT_ST_WAIT_ACK_END,  // DHT:  L~~~~~~~~H (≈80us)  -> start of response
    DHT_ST_WAIT_DATA,     // DHT:  H~~~~~~~~L (≈80us)  -> wait for the data
    // Loop start
    DHT_ST_TRANSMIT_BIT,  // DHT:  L~~~~H (50us)       -> data preamble
    DHT_ST_DATA_BIT,      // DHT:  H~~L (≈26us => 0) or H~~~~~~~L (≈70us => 1)
    // Loop end
    DHT_ST_END,           // DHT:  L~~~~H (50us) then bus released -> H (idle)
    DHT_ST_ERR,           // timeout or invalid pulse width
} Dht11State;

static void dht11_expect_high() {
    PORTA.PIN3CTRL &= ~PORT_ISC_gm;
    PORTA.PIN3CTRL |= PORT_ISC_RISING_gc;
}

static void dht11_expect_low() {
    PORTA.PIN3CTRL &= ~PORT_ISC_gm;
    PORTA.PIN3CTRL |= PORT_ISC_FALLING_gc;
}

static void dht11_disable_interrupt() {
    PORTA.PIN3CTRL &= ~PORT_ISC_gm;
    PORTA.PIN3CTRL |= PORT_ISC_INTDISABLE_gc;
}

static Dht11State dht11_response() {
    static Dht11State curr_state = DHT_ST_WAIT_ACK;
    static uint8_t data_count = 0;

    // We do bit-shifting in the vector form of the data, and use the struct
    // form to read it afterwards
    static union dht11_data {
        struct dht11_data_struct {
            int hum_int: 8;
            int hum_dec: 8;
            int temp_int: 8;
            int temp_dec: 8;
            int checksum: 8;
        } data;
        uint8_t bytes[5];
    } data;

    uint32_t last_interval = timer_get_and_reset_usec();

    switch (curr_state) {
        case DHT_ST_WAIT_ACK:
            curr_state = DHT_ST_WAIT_ACK_END;
            dht11_expect_high();
            break;

        case DHT_ST_WAIT_ACK_END:
            curr_state = DHT_ST_WAIT_DATA;
            dht11_expect_low();
            break;

        case DHT_ST_WAIT_DATA:
            data_count = 0;
            curr_state = DHT_ST_TRANSMIT_BIT;
            dht11_expect_high();
            break;

        case DHT_ST_TRANSMIT_BIT:
            curr_state = DHT_ST_DATA_BIT;
            dht11_expect_low();
            break;

        case DHT_ST_DATA_BIT:
            // Fill out the data bit by bit as it arrives
            data.bytes[data_count / 8] <<= 1;
            if (last_interval > DHT_DATA_TIME_THRESHOLD_US) {
                data.bytes[data_count / 8] |= 1;
            }
            data_count++;

            dht11_expect_high();

            if(data_count >= DHT_MAX_DATA_BITS) {
                data_count = 0;
                // Verify checksum: Last 8 bits must be the sum of the 32 previous ones
                // The 0xFF prevents the result (uint8_t) from being promoted to int on overflow
                if (data.bytes[4] == ((data.bytes[0] + data.bytes[1] + data.bytes[2] + data.bytes[3]) & 0xFF)) {
                    curr_state = DHT_ST_END;
                    temperature = data.data.temp_int;
                    humidity = data.data.hum_int;
                } else { // Checksum failed
                    curr_state = DHT_ST_ERR;
                }
                break;
            }

            curr_state = DHT_ST_TRANSMIT_BIT;
            break;

        case DHT_ST_ERR:
            result = DHT11_FAIL;
            curr_state = DHT_ST_WAIT_ACK;
            dht11_disable_interrupt();
            break;

        case DHT_ST_END:
            result = DHT11_SUCCESS;
        default:
            curr_state = DHT_ST_WAIT_ACK;
            dht11_disable_interrupt();
            timer_disable();
            break;
    }

    return curr_state;
}

void dht11_init() {
    _delay_ms(1000); // 1s wait recommended by the datasheet
    
    // set PA3 as output and set it to high state
    PORTA.DIRSET |= (1 << 3); 
    PORTA.OUTSET |= (1 << 3);
}

Dht11Result dht11_get_state() {
    return result;
}

void dht11_read_start() {
    // Send start signal
    PORTA.OUTCLR |= (1 << 3);
    _delay_ms(18);
    PORTA.OUTSET |= (1 << 3);

    // Set pin as input
    PORTA.DIRSET &= ~(1 << 3);

    dht11_expect_low();

    result = DHT11_RUNNING;

    timer_enable();
}

Dht11Result dht11_get_result(int8_t* temp, uint8_t* hum) {
    Dht11Result read_result = result;

    *temp = 0;
    *hum = 0;

    switch (read_result) {
    case DHT11_SUCCESS:
        *temp = temperature;
        *hum = humidity;
        break;
    case DHT11_FAIL:
        result = DHT11_IDLE;
        break;

    case DHT11_RUNNING:
    case DHT11_IDLE:
    default:
        break;
    }

    return read_result;
}

ISR(PORTA_PORT_vect) {
    dht11_response();
    PORTA_INTFLAGS |= (1 << 3);
}
