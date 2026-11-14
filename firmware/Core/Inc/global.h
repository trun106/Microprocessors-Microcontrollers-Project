#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
// #include "lcd.h"
// #include "dht20.h"

/* 1. SYSTEM FSM STATES */
#define INIT                0

/* Automatic mode states (fsm_automatic.c) */
#define AUTO_RED1_GREEN2    1
#define AUTO_RED1_AMBER2    2
#define AUTO_GREEN1_RED2    3
#define AUTO_AMBER1_RED2    4

/* Manual mode states (fsm_manual.c) */
#define MAN_RED1_GREEN2     11
#define MAN_RED1_AMBER2     12
#define MAN_GREEN1_RED2     13
#define MAN_AMBER1_RED2     14

/* Tuning mode states - Time adjustment (fsm_tuning.c) */
#define TUNING_RED          21
#define TUNING_AMBER        22
#define TUNING_GREEN        23

/* 2. BUTTON & TIMER INDEX CONVENTIONS */
/* Button index passed to isButtonPressed(index) */
#define BTN_MODE            0   /* BTN_1 (PA8 - D7): Switch Mode                */
#define BTN_INC_SWITCH      1   /* BTN_2 (PA9 - D8): Increase time / Switch lane*/
#define BTN_DEC             2   /* BTN_3 (PC7 - D9): Decrease time              */
#define BTN_CONFIRM         3   /* BTN_4 (PB6 - D10): Confirm & save            */
#define BTN_RESET           4   /* BTN_USER (PC13): Reset to default            */

/* Software Timer index passed to setTimer(index, duration_ms) */
#define TIMER_TRAFFIC       0   /* Timer for Green/Amber/Red phase switching    */
#define TIMER_1SEC          1   /* 1000ms tick timer for LCD countdown          */
#define TIMER_BLINK         2   /* 500ms blink timer during Tuning mode         */
#define TIMER_DHT20         3   /* Periodic DHT20 sensor read timer (2000ms)    */

/* 3. SHARED GLOBAL VARIABLES (SHARED VARS) */
extern int status;              /* Current system state                         */

/* Active duration for each traffic light (unit: seconds) */
extern int time_red;
extern int time_amber;
extern int time_green;

/* Temporary variables used during Tuning mode adjustment (unit: seconds) */
extern int temp_red;
extern int temp_amber;
extern int temp_green;

/* Per-second countdown variables for both roads displayed on LCD in Auto mode */
extern int count_road1;
extern int count_road2;

/* Initialization and timing constraint validation functions (assigned to Tu) */
void global_init(void);
uint8_t validate_and_apply_timing(void);

#endif /* INC_GLOBAL_H_ */