#include <stdint.h>

typedef enum {
    DHT11_SUCCESS = 0,
    DHT11_FAIL,
    DHT11_IDLE,
    DHT11_RUNNING,
} Dht11Result;

void dht11_init();

void dht11_read_start();

Dht11Result dht11_get_state();

Dht11Result dht11_get_result(int8_t* temp, uint8_t* hum);

int get_test();

void set_test(int v);
