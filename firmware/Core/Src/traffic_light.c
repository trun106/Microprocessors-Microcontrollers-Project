/*
 * traffic_light.c
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#include "main.h"
#include "traffic_light.h"

// 2 signals -> 4 states combination table (from project manual section 3.2):
// (Signal A, Signal B)
// (0, 0) -> OFF
// (0, 1) -> GREEN
// (1, 0) -> AMBER
// (1, 1) -> RED

void traffic_init(void) {
    traffic_set(1, OFF);
    traffic_set(2, OFF);
}

void traffic_set(int road, int color) {
    GPIO_PinState pinA = GPIO_PIN_RESET;
    GPIO_PinState pinB = GPIO_PIN_RESET;

    switch (color) {
        case GREEN:
            pinA = GPIO_PIN_RESET;
            pinB = GPIO_PIN_SET;
            break;
        case AMBER:
            pinA = GPIO_PIN_SET;
            pinB = GPIO_PIN_RESET;
            break;
        case RED:
            pinA = GPIO_PIN_SET;
            pinB = GPIO_PIN_SET;
            break;
        case OFF:
        default:
            pinA = GPIO_PIN_RESET;
            pinB = GPIO_PIN_RESET;
            break;
    }

    if (road == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, pinA);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, pinB);
    } else if (road == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, pinA);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, pinB);
    }
}
