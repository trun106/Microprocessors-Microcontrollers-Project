/*
 * lcd.c
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#include "main.h"
#include "lcd.h"
#include "dht20.h"
#include "traffic_light.h"
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_TYPE_PCF8574    1
#define LCD_TYPE_GROVE      2

static uint8_t lcd_type = LCD_TYPE_PCF8574;
static uint8_t lcd_addr = (0x27 << 1);
static uint8_t lcd_present = 0;

static void lcd_busy_delay_ms(uint32_t ms) {
    for (volatile uint32_t m = 0; m < ms; m++) {
        for (volatile uint32_t i = 0; i < 1000; i++);
    }
}

void lcd_set_address(uint8_t addr_7bit) {
    lcd_addr = (addr_7bit << 1);
}

static void pcf8574_write_nibble(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble << 4) | (rs ? 0x01 : 0x00) | 0x08; /* 0x08 = Backlight ON */
    uint8_t buf[2];
    buf[0] = data | 0x04; /* EN High */
    buf[1] = data;        /* EN Low  */

    HAL_I2C_Master_Transmit(&hi2c1, lcd_addr, buf, 2, 50);
}

static HAL_StatusTypeDef pcf8574_send(uint8_t val, uint8_t rs) {
    uint8_t rs_bl = (rs ? 0x01 : 0x00) | 0x08; /* Backlight ON */
    uint8_t high  = (val & 0xF0) | rs_bl;
    uint8_t low   = ((val << 4) & 0xF0) | rs_bl;
    uint8_t buf[4] = {
        high | 0x04, high,
        low  | 0x04, low
    };
    return HAL_I2C_Master_Transmit(&hi2c1, lcd_addr, buf, 4, 10);
}

static HAL_StatusTypeDef lcd_tx_byte(uint8_t val, uint8_t rs) {
    if (!lcd_present) {
        return HAL_ERROR;
    }
    if (lcd_type == LCD_TYPE_PCF8574) {
        return pcf8574_send(val, rs);
    }
    uint8_t buf[2] = {rs ? 0x40 : 0x80, val};
    return HAL_I2C_Master_Transmit(&hi2c1, lcd_addr, buf, 2, 10);
}

static HAL_StatusTypeDef lcd_tx_cmd(uint8_t cmd) {
    return lcd_tx_byte(cmd, 0);
}

static HAL_StatusTypeDef lcd_tx_data(uint8_t data) {
    return lcd_tx_byte(data, 1);
}

static HAL_StatusTypeDef lcd_write_line(uint8_t row_cmd, const char *str) {
    if (lcd_tx_cmd(row_cmd) != HAL_OK) {
        return HAL_ERROR;
    }
    while (*str) {
        if (lcd_tx_data((uint8_t)*str++) != HAL_OK) {
            return HAL_ERROR;
        }
    }
    return HAL_OK;
}

static void lcd_write_lines(const char *line1, const char *line2) {
    if (!lcd_present) {
        return;
    }
    if (lcd_write_line(0x80, line1) != HAL_OK) {
        return;
    }
    (void)lcd_write_line(0xC0, line2);
}

void lcd_send_cmd(uint8_t cmd) {
    (void)lcd_tx_cmd(cmd);
}

void lcd_send_data(uint8_t data) {
    (void)lcd_tx_data(data);
}

void lcd_clear(void) {
    if (!lcd_present || lcd_tx_cmd(0x01) != HAL_OK) {
        return;
    }
    /* ~1.6ms execution delay for HD44780 clear display without HAL_Delay */
    lcd_busy_delay_ms(2);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + (col & 0x0F)) : (0xC0 + (col & 0x0F));
    lcd_send_cmd(addr);
}

void lcd_print_char(char c) {
    lcd_send_data((uint8_t)c);
}

void lcd_print_string(const char *str) {
    if (!lcd_present) {
        return;
    }
    while (*str) {
        if (lcd_tx_data((uint8_t)*str++) != HAL_OK) {
            return;
        }
    }
}

void lcd_print_int(int val) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", val);
    lcd_print_string(buf);
}

void lcd_print_float(float val, uint8_t decimals) {
    char buf[16];
    int int_part = (int)val;
    float frac = val - (float)int_part;
    if (frac < 0.0f) frac = -frac;

    if (decimals == 1) {
        int frac_part = (int)(frac * 10.0f + 0.5f);
        snprintf(buf, sizeof(buf), "%d.%d", int_part, frac_part);
    } else {
        int frac_part = (int)(frac * 100.0f + 0.5f);
        snprintf(buf, sizeof(buf), "%d.%02d", int_part, frac_part);
    }
    lcd_print_string(buf);
}

void lcd_init(void) {
    lcd_present = 0;
    lcd_busy_delay_ms(50);

    /* Detect device on I2C bus */
    static const uint8_t known_addrs[3] = {0x27, 0x3F, 0x3E};
    for (uint8_t i = 0; i < 3; i++) {
        HAL_StatusTypeDef st = HAL_I2C_IsDeviceReady(&hi2c1, (known_addrs[i] << 1), 2, 20);
        if (st == HAL_OK) {
            lcd_addr = (known_addrs[i] << 1);
            lcd_type = (known_addrs[i] == 0x3E) ? LCD_TYPE_GROVE : LCD_TYPE_PCF8574;
            lcd_present = 1;
            break;
        }
        if (st == HAL_BUSY) {
            return;
        }
    }

    if (!lcd_present) {
        /* General scan fallback (skipping DHT20 address 0x38) */
        for (uint8_t a = 1; a < 128; a++) {
            if (a == 0x38) continue;
            HAL_StatusTypeDef st = HAL_I2C_IsDeviceReady(&hi2c1, (a << 1), 1, 10);
            if (st == HAL_OK) {
                lcd_addr = (a << 1);
                lcd_type = (a == 0x3E) ? LCD_TYPE_GROVE : LCD_TYPE_PCF8574;
                lcd_present = 1;
                break;
            }
            if (st == HAL_BUSY) {
                break;
            }
        }
    }

    if (!lcd_present) {
        return;
    }

    if (lcd_type == LCD_TYPE_PCF8574) {
        /* Standard 4-bit HD44780 initialization sequence */
        pcf8574_write_nibble(0x03, 0);
        lcd_busy_delay_ms(5);
        pcf8574_write_nibble(0x03, 0);
        lcd_busy_delay_ms(5);
        pcf8574_write_nibble(0x03, 0);
        lcd_busy_delay_ms(1);
        pcf8574_write_nibble(0x02, 0); /* 4-bit mode */
        lcd_busy_delay_ms(1);

        lcd_send_cmd(0x28); /* 2 lines, 5x8 font */
        lcd_send_cmd(0x0C); /* Display ON, Cursor OFF, Blink OFF */
        lcd_send_cmd(0x06); /* Increment cursor */
        lcd_clear();
    } else {
        /* Grove LCD initialization */
        lcd_busy_delay_ms(50);
        lcd_send_cmd(0x28); /* 2 lines */
        lcd_busy_delay_ms(5);
        lcd_send_cmd(0x0C); /* Display ON */
        lcd_send_cmd(0x06); /* Entry mode */
        lcd_clear();

        /* Optional Grove RGB backlight setup (0x62) */
        if (HAL_I2C_IsDeviceReady(&hi2c1, (0x62 << 1), 2, 20) == HAL_OK) {
            uint8_t rgb_init[2] = {0x00, 0x00};
            HAL_I2C_Master_Transmit(&hi2c1, (0x62 << 1), rgb_init, 2, 50);
            uint8_t rgb_out[2] = {0x08, 0xFF};
            HAL_I2C_Master_Transmit(&hi2c1, (0x62 << 1), rgb_out, 2, 50);
            uint8_t set_r[2] = {0x04, 255};
            uint8_t set_g[2] = {0x03, 255};
            uint8_t set_b[2] = {0x02, 255};
            HAL_I2C_Master_Transmit(&hi2c1, (0x62 << 1), set_r, 2, 50);
            HAL_I2C_Master_Transmit(&hi2c1, (0x62 << 1), set_g, 2, 50);
            HAL_I2C_Master_Transmit(&hi2c1, (0x62 << 1), set_b, 2, 50);
        }
    }
}

static const char* color_to_str(int color) {
    switch (color) {
        case RED:   return "R";
        case GREEN: return "G";
        case AMBER: return "A";
        default:    return "O";
    }
}

static void format_temp_hum(char *buf, size_t size, float temp, float hum) {
    int t_int = (int)temp;
    int t_frac = (int)((temp - (float)t_int) * 10.0f);
    if (t_frac < 0) t_frac = -t_frac;

    int h_int = (int)hum;
    int h_frac = (int)((hum - (float)h_int) * 10.0f);
    if (h_frac < 0) h_frac = -h_frac;

    char tmp[24];
    snprintf(tmp, sizeof(tmp), "T:%d.%dC  H:%d.%d%%", t_int, t_frac, h_int, h_frac);
    snprintf(buf, size, "%-16s", tmp);
}

void lcd_show_auto(int r1_color, int r1_time, int r2_color, int r2_time) {
    if (!lcd_present) return;

    char line1[32];
    char line2[32];

    /* Line 1: e.g. "R1:R05  R2:G03  " (16 characters) */
    snprintf(line1, sizeof(line1), "R1:%s%02d  R2:%s%02d  ",
             color_to_str(r1_color), r1_time,
             color_to_str(r2_color), r2_time);

    /* Line 2: DHT20 Environment info e.g. "T:28.5C  H:65.2%" */
    if (dht20_valid) {
        format_temp_hum(line2, sizeof(line2), dht20_temperature, dht20_humidity);
    } else {
        snprintf(line2, sizeof(line2), "T:--.-C  H:--.-%%");
    }

    lcd_write_lines(line1, line2);
}

void lcd_show_manual(const char *status_str) {
    if (!lcd_present) return;

    char line1[32];
    char line2[32];

    /* Line 1: e.g. "MAN: R1 - G2    " (16 characters) */
    snprintf(line1, sizeof(line1), "MAN: %-11s", status_str);

    /* Line 2: DHT20 Environment info */
    if (dht20_valid) {
        format_temp_hum(line2, sizeof(line2), dht20_temperature, dht20_humidity);
    } else {
        snprintf(line2, sizeof(line2), "T:--.-C  H:--.-%%");
    }

    lcd_write_lines(line1, line2);
}

void lcd_show_tuning(const char *title, int val, const char *msg) {
    if (!lcd_present) return;

    char line1[32];
    char line2[32];

    /* Line 1: e.g. "TUNE RED     05s" (16 characters) */
    snprintf(line1, sizeof(line1), "%-12s %02ds", title, val);

    /* Line 2: e.g. "[+]INC [-]DEC   " or "SAVED OK!       " */
    snprintf(line2, sizeof(line2), "%-16s", msg);

    lcd_write_lines(line1, line2);
}
