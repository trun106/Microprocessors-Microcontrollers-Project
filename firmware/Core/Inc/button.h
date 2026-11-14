/*
 * button.h
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NO_OF_BUTTONS 5

void button_init(void);
void button_reading(void);
int isButtonPressed(int index);
int isButtonPressed1s(int index);

#endif /* INC_BUTTON_H_ */
