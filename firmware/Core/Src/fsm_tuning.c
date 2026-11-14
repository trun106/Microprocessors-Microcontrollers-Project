#include "fsm_tuning.h"

static uint8_t blink_state = 0;

/* Helper to safely exit Tuning mode back to Automatic mode */
static void transition_tuning_to_auto(void) {
    /* Validate and apply parameters (keep old time_* if constraint fails) */
    validate_and_apply_timing();

    count_road1 = time_red;
    count_road2 = time_green;
    status      = AUTO_RED1_GREEN2;
    setTimer(TIMER_TRAFFIC, time_green * 1000);
    setTimer(TIMER_1SEC, 1000);
    // TRUNGDO: Clear LCD and redisplay AUTO mode UI
    lcd_clear();
    lcd_show_auto(RED, count_road1, GREEN, count_road2);
}

void fsm_tuning_run(void) {
    switch (status) {
        case TUNING_RED:
            /* Blink RED lights on both roads at 500ms period to indicate RED tuning */
            if (timer_flag[TIMER_BLINK] == 1) {
                blink_state = !blink_state;
                // HUYDO: If blink_state == 1, call traffic_set(1, RED) and traffic_set(2, RED)
                //        If blink_state == 0, call traffic_set(1, OFF) and traffic_set(2, OFF)
                traffic_set(1, blink_state ? RED : OFF);
                traffic_set(2, blink_state ? RED : OFF);
                setTimer(TIMER_BLINK, 500);
            }

            /* Increase / Decrease temp_red within [2..99] seconds */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                if (temp_red < 99) temp_red++;
                // TRUNGDO: Update new temp_red value on LCD
                lcd_show_tuning("TUNE RED", temp_red, "[+]INC [-]DEC");
            }
            if (isButtonPressed(BTN_DEC)) {
                if (temp_red > 2) temp_red--;
                // TRUNGDO: Update new temp_red value on LCD
                lcd_show_tuning("TUNE RED", temp_red, "[+]INC [-]DEC");
            }

            /* Press BTN_CONFIRM (BTN_4): Validate and save immediately if valid */
            if (isButtonPressed(BTN_CONFIRM)) {
                if (validate_and_apply_timing()) {
                    // TRUNGDO: Print saved confirmation message on LCD
                    lcd_show_tuning("TUNE RED", temp_red, "SAVED OK!");
                } else {
                    // TRUNGDO: Print error warning on LCD
                    lcd_show_tuning("TUNE RED", temp_red, "ERR: R!=G+A");
                }
            }

            /* Press BTN_MODE (BTN_1): Switch to Amber light tuning (TUNING_AMBER) */
            if (isButtonPressed(BTN_MODE)) {
                status = TUNING_AMBER;
                blink_state = 0;
                setTimer(TIMER_BLINK, 500);
                // TRUNGDO: Update LCD title to "TUNE AMBER"
                lcd_show_tuning("TUNE AMBER", temp_amber, "[+]INC [-]DEC");
            }
            break;

        case TUNING_AMBER:
            /* Blink AMBER lights on both roads at 500ms period */
            if (timer_flag[TIMER_BLINK] == 1) {
                blink_state = !blink_state;
                // HUYDO: Blink AMBER on both roads using traffic_set()
                traffic_set(1, blink_state ? AMBER : OFF);
                traffic_set(2, blink_state ? AMBER : OFF);
                setTimer(TIMER_BLINK, 500);
            }

            /* Increase / Decrease temp_amber within [1..10] seconds */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                if (temp_amber < 10) temp_amber++;
                // TRUNGDO: Update new temp_amber value on LCD
                lcd_show_tuning("TUNE AMBER", temp_amber, "[+]INC [-]DEC");
            }
            if (isButtonPressed(BTN_DEC)) {
                if (temp_amber > 1) temp_amber--;
                // TRUNGDO: Update new temp_amber value on LCD
                lcd_show_tuning("TUNE AMBER", temp_amber, "[+]INC [-]DEC");
            }

            /* Press BTN_CONFIRM (BTN_4) */
            if (isButtonPressed(BTN_CONFIRM)) {
                if (validate_and_apply_timing()) {
                    // TRUNGDO: Print saved confirmation message on LCD
                    lcd_show_tuning("TUNE AMBER", temp_amber, "SAVED OK!");
                } else {
                    // TRUNGDO: Print error warning on LCD
                    lcd_show_tuning("TUNE AMBER", temp_amber, "ERR: R!=G+A");
                }
            }

            /* Press BTN_MODE (BTN_1): Switch to Green light tuning (TUNING_GREEN) */
            if (isButtonPressed(BTN_MODE)) {
                status = TUNING_GREEN;
                blink_state = 0;
                setTimer(TIMER_BLINK, 500);
                // TRUNGDO: Update LCD title to "TUNE GREEN"
                lcd_show_tuning("TUNE GREEN", temp_green, "[+]INC [-]DEC");
            }
            break;

        case TUNING_GREEN:
            /* Blink GREEN lights on both roads at 500ms period */
            if (timer_flag[TIMER_BLINK] == 1) {
                blink_state = !blink_state;
                // HUYDO: Blink GREEN on both roads using traffic_set()
                traffic_set(1, blink_state ? GREEN : OFF);
                traffic_set(2, blink_state ? GREEN : OFF);
                setTimer(TIMER_BLINK, 500);
            }

            /* Increase / Decrease temp_green within [1..90] seconds */
            if (isButtonPressed(BTN_INC_SWITCH)) {
                if (temp_green < 90) temp_green++;
                // TRUNGDO: Update new temp_green value on LCD
                lcd_show_tuning("TUNE GREEN", temp_green, "[+]INC [-]DEC");
            }
            if (isButtonPressed(BTN_DEC)) {
                if (temp_green > 1) temp_green--;
                // TRUNGDO: Update new temp_green value on LCD
                lcd_show_tuning("TUNE GREEN", temp_green, "[+]INC [-]DEC");
            }

            /* Press BTN_CONFIRM (BTN_4) */
            if (isButtonPressed(BTN_CONFIRM)) {
                if (validate_and_apply_timing()) {
                    // TRUNGDO: Print saved confirmation message on LCD
                    lcd_show_tuning("TUNE GREEN", temp_green, "SAVED OK!");
                } else {
                    // TRUNGDO: Print error warning on LCD
                    lcd_show_tuning("TUNE GREEN", temp_green, "ERR: R!=G+A");
                }
            }

            /* Press BTN_MODE (BTN_1): Exit Tuning mode and return to AUTO_RED1_GREEN2 */
            if (isButtonPressed(BTN_MODE)) {
                transition_tuning_to_auto();
            }
            break;

        default:
            break;
    }
}
