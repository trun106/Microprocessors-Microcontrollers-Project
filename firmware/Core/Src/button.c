/*
 * button.c
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#include "main.h"
#include "button.h"

// 10ms tick timer, so 100 ticks = 1000ms = 1 second
#define DURATION_FOR_AUTO_INCREASING    100
#define AUTO_REPEAT_CYCLE               20  /* 200ms per step when holding */

#define BUTTON_IS_PRESSED               GPIO_PIN_RESET
#define BUTTON_IS_RELEASED              GPIO_PIN_SET

static GPIO_TypeDef *buttonPort[NO_OF_BUTTONS] = {
    BTN_1_GPIO_Port,
    BTN_2_GPIO_Port,
    BTN_3_GPIO_Port,
    BTN_4_GPIO_Port,
    BTN_USER_GPIO_Port
};

static uint16_t buttonPin[NO_OF_BUTTONS] = {
    BTN_1_Pin,
    BTN_2_Pin,
    BTN_3_Pin,
    BTN_4_Pin,
    BTN_USER_Pin
};

// Final debounced state
static GPIO_PinState buttonBuffer[NO_OF_BUTTONS] = {
    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED
};

// Debounce filter buffers
static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS] = {
    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED
};
static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS] = {
    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED
};

// Press event flags (cleared upon read)
static uint8_t flagForButtonPressed[NO_OF_BUTTONS] = {0};

// Long press (1s) flags and counters
static uint8_t flagForButtonPress1s[NO_OF_BUTTONS] = {0};
static uint16_t counterForButtonPress1s[NO_OF_BUTTONS] = {0};

void button_init(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        buttonBuffer[i] = BUTTON_IS_RELEASED;
        debounceButtonBuffer1[i] = BUTTON_IS_RELEASED;
        debounceButtonBuffer2[i] = BUTTON_IS_RELEASED;
        flagForButtonPressed[i] = 0;
        flagForButtonPress1s[i] = 0;
        counterForButtonPress1s[i] = 0;
    }
}

// Called periodically every 10ms
void button_reading(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];
        debounceButtonBuffer1[i] = HAL_GPIO_ReadPin(buttonPort[i], buttonPin[i]);

        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i]) {
            if (buttonBuffer[i] != debounceButtonBuffer1[i]) {
                // State change detected
                buttonBuffer[i] = debounceButtonBuffer1[i];
                if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
                    flagForButtonPressed[i] = 1;
                    counterForButtonPress1s[i] = 0;
                    flagForButtonPress1s[i] = 0;
                }
            } else {
                // State maintained
                if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
                    if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
                        counterForButtonPress1s[i]++;
                    } else {
                        flagForButtonPress1s[i] = 1;
                        // Auto-repeat when held > 1s ONLY for BTN_2 (INC) and BTN_3 (DEC)
                        if (i == 1 || i == 2) {
                            if ((counterForButtonPress1s[i] - DURATION_FOR_AUTO_INCREASING) % AUTO_REPEAT_CYCLE == 0) {
                                flagForButtonPressed[i] = 1;
                            }
                        }
                        counterForButtonPress1s[i]++;
                    }
                } else {
                    counterForButtonPress1s[i] = 0;
                    flagForButtonPress1s[i] = 0;
                }
            }
        }
    }
}

int isButtonPressed(int index) {
    if (index < 0 || index >= NO_OF_BUTTONS) return 0;
    if (flagForButtonPressed[index] == 1) {
        flagForButtonPressed[index] = 0; // Clear after reading
        return 1;
    }
    return 0;
}

int isButtonPressed1s(int index) {
    if (index < 0 || index >= NO_OF_BUTTONS) return 0;
    return (flagForButtonPress1s[index] == 1);
}

void button_clear(int index) {
    if (index >= 0 && index < NO_OF_BUTTONS) {
        flagForButtonPressed[index] = 0;
        flagForButtonPress1s[index] = 0;
        counterForButtonPress1s[index] = 0;
    }
}

void button_clear_all(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        flagForButtonPressed[i] = 0;
        flagForButtonPress1s[i] = 0;
        counterForButtonPress1s[i] = 0;
    }
}
