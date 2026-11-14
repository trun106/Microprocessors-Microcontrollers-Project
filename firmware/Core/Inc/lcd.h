/*
 * lcd.h
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

void lcd_init(void);
void lcd_set_address(uint8_t addr_7bit);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_send_cmd(uint8_t cmd);
void lcd_send_data(uint8_t data);
void lcd_print_char(char c);
void lcd_print_string(const char *str);
void lcd_print_int(int val);
void lcd_print_float(float val, uint8_t decimals);

/* UI helper functions for FSM modes */
void lcd_show_auto(int r1_color, int r1_time, int r2_color, int r2_time);
void lcd_show_manual(const char *status_str);
void lcd_show_tuning(const char *title, int val, const char *msg);

#endif /* INC_LCD_H_ */
