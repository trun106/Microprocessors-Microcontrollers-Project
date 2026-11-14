/*
 * software_timer.h
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS     10
#define TIMER_CYCLE    10  /* 10 ms per scheduler tick */

extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration_ms);
void clearTimer(int index);
void timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
