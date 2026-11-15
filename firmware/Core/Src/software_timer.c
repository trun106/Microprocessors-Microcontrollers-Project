/*
 * software_timer.c
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#include "software_timer.h"

int timer_flag[MAX_TIMERS] = {0};
static int timer_counter[MAX_TIMERS] = {0};

void setTimer(int index, int duration_ms) {
    if (index < 0 || index >= MAX_TIMERS) return;
    timer_counter[index] = duration_ms / TIMER_CYCLE;
    timer_flag[index] = 0;
}

void clearTimer(int index) {
    if (index < 0 || index >= MAX_TIMERS) return;
    timer_counter[index] = 0;
    timer_flag[index] = 0;
}

void timer_run(void) {
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
