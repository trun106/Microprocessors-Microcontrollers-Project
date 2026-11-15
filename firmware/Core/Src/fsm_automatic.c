#include "fsm_automatic.h"

/* Helper to safely transition to Manual mode:
 * If currently in Green-Red, keep as is; if currently in Amber, transition to
 * Manual's Amber buffer phase so Amber finishes before holding steady. */
static void transition_auto_to_manual(int next_manual_state, uint8_t is_amber) {
    status = next_manual_state;
    if (is_amber) {
        setTimer(TIMER_TRAFFIC, time_amber * 1000);
    }
    // HUYDO: Clear LCD screen and print title "MODE: MANUAL"
    lcd_clear();
    lcd_show_manual(is_amber ? "WAIT AMBER..." : "MANUAL MODE");
}

void fsm_automatic_run(void) {
    /* Emergency Reset button (BTN_USER - PC13): restore system to default */
    if (isButtonPressed(BTN_RESET)) {
        global_init();
        lcd_clear();
        lcd_show_auto(RED, count_road1, GREEN, count_road2);
        return;
    }

    switch (status) {
        case INIT:
            /* Initial setup on power-up */
            count_road1 = time_red;
            count_road2 = time_green;
            status = AUTO_RED1_GREEN2;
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

            // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
            //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
            if (timer_flag[TIMER_1SEC] == 1) {
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(RED, count_road1, GREEN, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Road 2 Green time expired -> Switch to Road 2 Amber */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_RED1_AMBER2;
                count_road2 = time_amber;
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(RED, count_road1, AMBER, count_road2);
            }

            /* Safe mode switch: Auto -> Manual (Keep RED1 - GREEN2) */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_RED1_GREEN2, 0);
            }
            break;

        case AUTO_RED1_AMBER2:
            // HUYDO: Set Road 1 RED, Road 2 AMBER using traffic_set()
            traffic_set(1, RED);
            traffic_set(2, AMBER);

            // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
            //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
            if (timer_flag[TIMER_1SEC] == 1) {
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(RED, count_road1, AMBER, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Road 2 Amber time expired -> Swap lanes: Road 1 Green, Road 2 Red */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_GREEN1_RED2;
                count_road1 = time_green;
                count_road2 = time_red;
                setTimer(TIMER_TRAFFIC, time_green * 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(GREEN, count_road1, RED, count_road2);
            }

            /* Safe mode switch during Amber: Inherit Amber phase into Manual */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_RED1_AMBER2, 1);
            }
            break;

        case AUTO_GREEN1_RED2:
            // HUYDO: Set Road 1 GREEN, Road 2 RED using traffic_set()
            traffic_set(1, GREEN);
            traffic_set(2, RED);

            // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
            //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
            if (timer_flag[TIMER_1SEC] == 1) {
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(GREEN, count_road1, RED, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Road 1 Green time expired -> Switch to Road 1 Amber */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_AMBER1_RED2;
                count_road1 = time_amber;
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(AMBER, count_road1, RED, count_road2);
            }

            /* Safe mode switch: Auto -> Manual (Keep GREEN1 - RED2) */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_GREEN1_RED2, 0);
            }
            break;

        case AUTO_AMBER1_RED2:
            // TRUNGDO: Set Road 1 AMBER, Road 2 RED using traffic_set()
            traffic_set(1, AMBER);
            traffic_set(2, RED);

            // TRUNGDO: Check timer_flag[TIMER_1SEC] == 1 to decrement count_road1,
            //          count_road2, update LCD, and call setTimer(TIMER_1SEC, 1000)
            if (timer_flag[TIMER_1SEC] == 1) {
                if (count_road1 > 0) count_road1--;
                if (count_road2 > 0) count_road2--;
                lcd_show_auto(AMBER, count_road1, RED, count_road2);
                setTimer(TIMER_1SEC, 1000);
            }

            /* Road 1 Amber time expired -> Return to Road 1 Red, Road 2 Green */
            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = AUTO_RED1_GREEN2;
                count_road1 = time_red;
                count_road2 = time_green;
                setTimer(TIMER_TRAFFIC, time_green * 1000);
                // TRUNGDO: Update LCD on phase transition
                lcd_show_auto(RED, count_road1, GREEN, count_road2);
            }

            /* Safe mode switch during Amber: Inherit Amber phase into Manual */
            if (isButtonPressed(BTN_MODE)) {
                transition_auto_to_manual(MAN_AMBER1_RED2, 1);
            }
            break;

        default:
            break;
    }
}
