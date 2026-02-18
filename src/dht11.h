/***************************************************************************
 * @file
 * @brief Provide functions for controlling the DHT11 temperature and humidity 
 * sensor connected to the Attiny202 microcontroller, in the 7th pin (PA3).
 * Due to the limited program memory of the Attiny202, only the integer portion
 * of the temperature and humidity values is used, to avoid dealing with floating
 * point.
 *
 * The datasheet used as a base for this library can be found at:
 * - https://www.mouser.com/datasheet/2/758/DHT11-Technical-Data-Sheet-Translated-Version-1143054.pdf
 *
 * @author Leonardo Costa
 * @date 2026-02-03
 *
 **************************************************************************/

#include <stdint.h>

typedef enum {
    DHT11_SUCCESS = 0,
    DHT11_FAIL,
    DHT11_IDLE,
    DHT11_RUNNING,
} Dht11Result;

/**
 * @brief Initialize the DHT11 sensor connected to pin 7 (PA3)
 */
void dht11_init();


/**
 * @brief Start a read operation on the DHT11. Before getting the read result, 
 *        you must check the current state with dht11_get_state.
 */
void dht11_read_start();

/**
 * @return The current DHT11 state. If the return value is DHT11_SUCCESS,
 *         you can get the result with dht11_get_result.
 */
Dht11Result dht11_get_state();

/**
 * @brief Get the result of the last temperature and humidity read.
 *
 * @param[out] temp The temperature read by the sensor, if the current state 
 *                  is DHT11_SUCCESS. 0 otherwise.
 * @param[out] hum  The humidity read by the sensor, if the current state is 
 *                  DHT11_SUCCESS. 0 otherwise.
 * @return The state at the moment the call was made
 */
Dht11Result dht11_get_result(int8_t* temp, uint8_t* hum);
