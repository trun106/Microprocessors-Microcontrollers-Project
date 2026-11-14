#include "fsm_manual.h"

/* Helper to transition from Manual to Tuning Mode:
 * Copy current durations to temporary variables and start blinking Red at 2Hz */
static void transition_manual_to_tuning(void) {
    temp_red   = time_red;
    temp_amber = time_amber;
    temp_green = time_green;
    status     = TUNING_RED;
    setTimer(TIMER_BLINK, 500);
    // TRUNGDO: Clear LCD screen and print initial TUNING_RED UI
}

void fsm_manual_run(void) {
    switch (status) {
        case MAN_RED1_GREEN2:
            /* Static state: Road 1 Red, Road 2 Green */
            // HUYDO: Set Road 1 RED, Road 2 GREEN using traffic_set()
            // TRUNGDO: Display LCD status "MAN: R1 - G2"

            /* Press BTN_2 (BTN_INC_SWITCH): trigger Amber buffer phase before switching lanes */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                status = MAN_RED1_AMBER2;
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                // TRUNGDO: Update LCD "WAIT AMBER..."
            }

            /* Press BTN_1 (BTN_MODE): Switch to Tuning mode */
            if (isButtonPressed(BTN_MODE)) {
                transition_manual_to_tuning();
            }
            break;

        case MAN_RED1_AMBER2:
            /* Safe buffer phase: Wait for Amber duration to expire (ignore BTN_INC_SWITCH) */
            // HUYDO: Set Road 1 RED, Road 2 AMBER using traffic_set()

            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = MAN_GREEN1_RED2;
                // TRUNGDO: Update LCD "MAN: G1 - R2"
            }

            /* If BTN_MODE is pressed: still allow switching to Tuning mode */
            if (isButtonPressed(BTN_MODE)) {
                transition_manual_to_tuning();
            }
            break;

        case MAN_GREEN1_RED2:
            /* Static state: Road 1 Green, Road 2 Red */
            // HUYDO: Set Road 1 GREEN, Road 2 RED using traffic_set()
            // TRUNGDO: Display LCD status "MAN: G1 - R2"

            /* Press BTN_2 (BTN_INC_SWITCH): trigger Road 1 Amber buffer phase */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                status = MAN_AMBER1_RED2;
                setTimer(TIMER_TRAFFIC, time_amber * 1000);
                // TRUNGDO: Update LCD "WAIT AMBER..."
            }

            /* Press BTN_1 (BTN_MODE): Switch to Tuning mode */
            if (isButtonPressed(BTN_MODE)) {
                transition_manual_to_tuning();
            }
            break;

        case MAN_AMBER1_RED2:
            /* Safe buffer phase: Wait for Road 1 Amber duration to expire */
            // HUYDO: Set Road 1 AMBER, Road 2 RED using traffic_set()

            if (timer_flag[TIMER_TRAFFIC] == 1) {
                status = MAN_RED1_GREEN2;
                // TRUNGDO: Update LCD "MAN: R1 - G2"
            }

            /* If BTN_MODE is pressed: still allow switching to Tuning mode */
            if (isButtonPressed(BTN_MODE)) {
                transition_manual_to_tuning();
            }
            break;

        default:
            break;
    }
}