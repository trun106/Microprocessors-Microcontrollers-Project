#include "fsm_automatic.h"

/* Helper to safely transition to Manual mode:
 * If currently in Green-Red, keep as is; if currently in Amber, transition to
 * Manual's Amber buffer phase so Amber finishes before holding steady. */
static void transition_auto_to_manual(int next_manual_state, uint8_t is_amber) {
    status = next_manual_state;
    button_clear_all();
    setTimer(TIMER_1SEC, 1000); /* Periodic 1s refresh for DHT20 on Manual LCD */
    if (is_amber) {
        setTimer(TIMER_TRAFFIC, time_amber * 1000);
        // TRUNGDO: Update LCD "WAIT AMBER..."
        lcd_show_manual("WAIT AMBER...");
    } else {
        // TRUNGDO: Update LCD manual mode state
        lcd_show_manual(next_manual_state == MAN_RED1_GREEN2 ? "R1 - G2" : "G1 - R2");
    }
}

void fsm_automatic_run(void) {
    /* Emergency Reset button (BTN_USER - PC13): restore system to default */
    if (isButtonPressed(BTN_RESET)) {
        global_init();
        button_clear_all();
        /* Fall through directly into case INIT below */
    }

    switch (status) {
        case INIT:
            /* Initial setup on power-up or reset */
            count_road1 = time_red;
            count_road2 = time_green;
            status = AUTO_RED1_GREEN2;
            // HUYDO: Set initial traffic light state
            traffic_set(1, RED);
            traffic_set(2, GREEN);
            button_clear_all();
            setTimer(TIMER_TRAFFIC, time_green * 1000);
            setTimer(TIMER_1SEC, 1000);
            // TRUNGDO: Initialize LCD screen for AUTO mode
            lcd_clear();
            lcd_show_auto(RED, count_road1, GREEN, count_road2);
            break;

        case AUTO_RED1_GREEN2:
            // HUYDO: Set Road 1 RED, Road 2 GREEN using traffic_set()
            traffic_set(1, RED);
            traffic_set(2, GREEN);

            /* Road 2 Green time expired -> Switch to Road 2 Amber (Check FIRST to avoid double redraw) */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_RED1_AMBER2;
                if (count_road1 > 0) count_road1--;
                count_road2 = time_amber;
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                setTimer(TIMER_1SEC, 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(RED, count_road1, AMBER, count_road2);
            } else if (timer_flag[TIMER_1SEC] == 1) {
                // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
                //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(RED, count_road1, GREEN, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Safe mode switch: Auto -> Manual (Keep RED1 - GREEN2) */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_RED1_GREEN2, 0);
            } else {
                /* Discard unused buttons in AUTO mode */
                button_clear(BTN_INC_SWITCH);
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        case AUTO_RED1_AMBER2:
            // HUYDO: Set Road 1 RED, Road 2 AMBER using traffic_set()
            traffic_set(1, RED);
            traffic_set(2, AMBER);

            /* Road 2 Amber time expired -> Swap lanes: Road 1 Green, Road 2 Red */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_GREEN1_RED2;
                count_road1 = time_green;
                count_road2 = time_red;
                setTimer(TIMER_TRAFFIC, time_green * 1000);
                setTimer(TIMER_1SEC, 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(GREEN, count_road1, RED, count_road2);
            } else if (timer_flag[TIMER_1SEC] == 1) {
                // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
                //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(RED, count_road1, AMBER, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Safe mode switch during Amber: Inherit Amber phase into Manual */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_RED1_AMBER2, 1);
            } else {
                button_clear(BTN_INC_SWITCH);
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        case AUTO_GREEN1_RED2:
            // HUYDO: Set Road 1 GREEN, Road 2 RED using traffic_set()
            traffic_set(1, GREEN);
            traffic_set(2, RED);

            /* Road 1 Green time expired -> Switch to Road 1 Amber */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_AMBER1_RED2;
                count_road1 = time_amber;
                if (count_road2 > 0) count_road2--;
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                setTimer(TIMER_1SEC, 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(AMBER, count_road1, RED, count_road2);
            } else if (timer_flag[TIMER_1SEC] == 1) {
                // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
                //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(GREEN, count_road1, RED, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Safe mode switch: Auto -> Manual (Keep GREEN1 - RED2) */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_GREEN1_RED2, 0);
            } else {
                button_clear(BTN_INC_SWITCH);
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        case AUTO_AMBER1_RED2:
            // TRUNGDO: Set Road 1 AMBER, Road 2 RED using traffic_set()
            traffic_set(1, AMBER);
            traffic_set(2, RED);

            /* Road 1 Amber time expired -> Return to Road 1 Red, Road 2 Green */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_RED1_GREEN2;
                count_road1 = time_red;
                count_road2 = time_green;
                setTimer(TIMER_TRAFFIC, time_green * 1000);
                setTimer(TIMER_1SEC, 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(RED, count_road1, GREEN, count_road2);
            } else if (timer_flag[TIMER_1SEC] == 1) {
                // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
                //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(AMBER, count_road1, RED, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Safe mode switch during Amber: Inherit Amber phase into Manual */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_AMBER1_RED2, 1);
            } else {
                button_clear(BTN_INC_SWITCH);
                button_clear(BTN_DEC);
                button_clear(BTN_CONFIRM);
            }
            break;

        default:
            break;
    }
}
