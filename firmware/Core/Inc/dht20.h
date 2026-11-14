/*
 * dht20.h
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR      (0x38 << 1)

extern float dht20_temperature;
extern float dht20_humidity;
extern uint8_t dht20_valid;

uint8_t dht20_init(void);
uint8_t dht20_read(float *temperature, float *humidity);
void dht20_task(void);

#endif /* INC_DHT20_H_ */
