/* scheduler.h - cooperative scheduler API (same for O(N) and O(1)) */
#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <stdint.h>

#define SCH_MAX_TASKS   40
#define NO_TASK_ID      0u
#define TICK_MS         10u     /* timer interrupt period (ms) */

void     SCH_Init(void);
void     SCH_Update(void);          /* call from the timer ISR      */
void     SCH_Dispatch_Tasks(void);  /* call from while(1) in main() */
/* DELAY, PERIOD in ticks; PERIOD = 0 -> one-shot task */
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);  /* 1 = deleted, 0 = not found */

#endif
