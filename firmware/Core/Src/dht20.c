/*
 * dht20.c
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#include "main.h"
#include "dht20.h"
#include "scheduler.h"

extern I2C_HandleTypeDef hi2c1;

float dht20_temperature = 0.0f;
float dht20_humidity = 0.0f;
uint8_t dht20_valid = 0;
static uint8_t dht20_present = 0;

static void dht20_busy_delay_ms(uint32_t ms) {
    for (volatile uint32_t m = 0; m < ms; m++) {
        for (volatile uint32_t i = 0; i < 1000; i++);
    }
}

static uint8_t dht20_calc_crc(uint8_t *data, uint8_t len) {
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ 0x31;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

uint8_t dht20_init(void) {
    dht20_present = 0;
    dht20_busy_delay_ms(100); // Wait 100ms after power-on per datasheet

    if (HAL_I2C_IsDeviceReady(&hi2c1, DHT20_I2C_ADDR, 2, 50) != HAL_OK) {
        return 0;
    }

    uint8_t status = 0;
    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, &status, 1, 50) == HAL_OK) {
        if ((status & 0x18) != 0x18) {
            uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
            HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, init_cmd, 3, 50);
            dht20_busy_delay_ms(10);
        }
        dht20_present = 1;
        return 1;
    }
    return 0;
}

/* One-shot task executed 80ms after measurement trigger */
void dht20_read_callback(void) {
    uint8_t buf[7];

    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, buf, 7, 50) != HAL_OK) {
        return;
    }

    // Check busy bit (Bit 7 of status byte)
    if ((buf[0] & 0x80) != 0) {
        return;
    }

    // Verify CRC-8 checksum
    if (dht20_calc_crc(buf, 6) != buf[6]) {
        return;
    }

    uint32_t raw_hum = ((uint32_t)buf[1] << 12) | ((uint32_t)buf[2] << 4) | ((uint32_t)buf[3] >> 4);
    dht20_humidity = ((float)raw_hum * 100.0f) / 1048576.0f;

    uint32_t raw_temp = (((uint32_t)buf[3] & 0x0F) << 16) | ((uint32_t)buf[4] << 8) | (uint32_t)buf[5];
    dht20_temperature = (((float)raw_temp * 200.0f) / 1048576.0f) - 50.0f;

    dht20_valid = 1;
}

uint8_t dht20_read(float *temperature, float *humidity) {
    if (dht20_valid) {
        if (temperature) *temperature = dht20_temperature;
        if (humidity) *humidity = dht20_humidity;
        return 1;
    }
    return 0;
}

/* Periodic task: sends trigger command and schedules one-shot read task after 90ms (9 ticks) */
void dht20_task(void) {
    if (!dht20_present) return;

    uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, trigger_cmd, 3, 50) == HAL_OK) {
        /* Schedule one-shot task to read after 90ms (9 ticks of 10ms) without any HAL_Delay */
        SCH_Add_Task(dht20_read_callback, 9, 0);
    }
}
