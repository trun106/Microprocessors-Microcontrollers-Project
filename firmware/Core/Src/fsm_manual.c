#include "fsm_manual.h"

/* Helper to transition from Manual to Tuning Mode:
 * Copy current durations to temporary variables and start blinking Red at 2Hz */
static void transition_manual_to_tuning(void) {
    temp_red   = time_red;
    temp_amber = time_amber;
    temp_green = time_green;
    status     = TUNING_RED;
    button_clear_all();
    traffic_set(1, RED);
    traffic_set(2, RED);
    setTimer(TIMER_BLINK, 500);
    lcd_show_tuning("TUNE RED", temp_red, "[+]INC [-]DEC");
}

void fsm_manual_run(void) {
    switch (status) {
        case MAN_RED1_GREEN2:
            /* Static state: Road 1 Red, Road 2 Green */
            traffic_set(1, RED);
            traffic_set(2, GREEN);

            /* Refresh DHT20 reading on LCD every 1s (not every 50ms) */
            if (timer_flag[TIMER_1SEC] == 1) {
                lcd_show_manual("R1 - G2");
                setTimer(TIMER_1SEC, 1000);
            }

            /* Press BTN_2 (BTN_INC_SWITCH): trigger Amber buffer phase before switching lanes */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                status = MAN_RED1_AMBER2;
                button_clear_all();
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                setTimer(TIMER_1SEC, 1000);
                lcd_show_manual("WAIT AMBER...");
            } else if (isButtonPressed(BTN_MODE)) {
                /* Press BTN_1 (BTN_MODE): Switch to Tuning mode */
                transition_manual_to_tuning();
            } else {
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        case MAN_RED1_AMBER2:
            /* Safe buffer phase: Wait for Amber duration to expire */
            traffic_set(1, RED);
            traffic_set(2, AMBER);

            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = MAN_GREEN1_RED2;
                button_clear_all();
                setTimer(TIMER_1SEC, 1000);
                lcd_show_manual("G1 - R2");
            } else if (timer_flag[TIMER_1SEC] == 1) {
                lcd_show_manual("WAIT AMBER...");
                setTimer(TIMER_1SEC, 1000);
            }

            /* If BTN_MODE is pressed: still allow switching to Tuning mode */
            if (isButtonPressed(BTN_MODE)) {
                transition_manual_to_tuning();
            } else {
                /* Discard all other button presses during Amber buffer phase */
                button_clear(BTN_INC_SWITCH);
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        case MAN_GREEN1_RED2:
            /* Static state: Road 1 Green, Road 2 Red */
            traffic_set(1, GREEN);
            traffic_set(2, RED);

            /* Refresh DHT20 reading on LCD every 1s (not every 50ms) */
            if (timer_flag[TIMER_1SEC] == 1) {
                lcd_show_manual("G1 - R2");
                setTimer(TIMER_1SEC, 1000);
            }

            /* Press BTN_2 (BTN_INC_SWITCH): trigger Road 1 Amber buffer phase */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                status = MAN_AMBER1_RED2;
                button_clear_all();
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                setTimer(TIMER_1SEC, 1000);
                lcd_show_manual("WAIT AMBER...");
            } else if (isButtonPressed(BTN_MODE)) {
                /* Press BTN_1 (BTN_MODE): Switch to Tuning mode */
                transition_manual_to_tuning();
            } else {
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        case MAN_AMBER1_RED2:
            /* Safe buffer phase: Wait for Road 1 Amber duration to expire */
            traffic_set(1, AMBER);
            traffic_set(2, RED);

            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = MAN_RED1_GREEN2;
                button_clear_all();
                setTimer(TIMER_1SEC, 1000);
                lcd_show_manual("R1 - G2");
            } else if (timer_flag[TIMER_1SEC] == 1) {
                lcd_show_manual("WAIT AMBER...");
                setTimer(TIMER_1SEC, 1000);
            }

            /* If BTN_MODE is pressed: still allow switching to Tuning mode */
            if (isButtonPressed(BTN_MODE)) {
                transition_manual_to_tuning();
            } else {
                /* Discard all other button presses during Amber buffer phase */
                button_clear(BTN_INC_SWITCH);
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        default:
            break;
    }
}
