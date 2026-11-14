#include "global.h"

/* Initialize initial system state */
int status = INIT;

/* Default initial durations: Red = Green + Amber */
int time_red   = 5;
int time_amber = 2;
int time_green = 3;

/* Temporary variables for Tuning mode */
int temp_red   = 5;
int temp_amber = 2;
int temp_green = 3;

/* Countdown variables for LCD display */
int count_road1 = 5;
int count_road2 = 3;

void global_init(void) {
    status      = INIT;
    time_red    = 5;
    time_amber  = 2;
    time_green  = 3;
    temp_red    = time_red;
    temp_amber  = time_amber;
    temp_green  = time_green;
    count_road1 = time_red;
    count_road2 = time_green;
}

/* Check timing constraint: Red == Green + Amber */
uint8_t validate_and_apply_timing(void) {
    if (temp_red >= 2 && temp_amber >= 1 && temp_green >= 1 &&
        (temp_red == (temp_green + temp_amber))) {
        time_red   = temp_red;
        time_amber = temp_amber;
        time_green = temp_green;
        return 1;
    }
    /* Invalid */
    temp_red   = time_red;
    temp_amber = time_amber;
    temp_green = time_green;
    return 0;
}