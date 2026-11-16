#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"

/* Chu trình (nút 1 = bước tiếp theo):
 *   MAN_INIT (khởi tạo 1 lần) -> MAN_ALL_RED (đỏ-đỏ) -> R1G2 -> [nút 1] -> R1A2 -(timer)-> G1R2 -> [nút 1] -> A1R2 -(timer)-> R1G2
 * Pha vàng tự kết thúc sau time_amber và bỏ qua nút nhấn => luôn qua vàng trước khi đổi sang đỏ.
 * Nút 0: MANUAL -> TUNING. */
void fsm_manual_run(void) {
    switch (status) {
        case MAN_INIT:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_RED);
            lcd_set_cursor(0, 0);
            lcd_print_str("MODE: MANUAL    ");
            button_clear_flags(); // Đảm bảo không còn cờ nút nào sót lại
            status = MAN_ALL_RED;
            break;

        case MAN_ALL_RED:
            /* dừng ở đỏ-đỏ đến khi người dùng bấm nút 1 */
            if (isButtonPressed(1)) status = MAN_RED1_GREEN2;
            break;

        case MAN_RED1_GREEN2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);
            if (isButtonPressed(1)) {
                status = MAN_RED1_AMBER2;
                setTimer(0, time_amber * 1000);
            }
            break;

        case MAN_RED1_AMBER2:
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_YELLOW);
            (void)isButtonPressed(1);            /* bỏ qua nút trong pha vàng */
            if (timer_flag[0]) status = MAN_GREEN1_RED2;
            break;

        case MAN_GREEN1_RED2:
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);
            if (isButtonPressed(1)) {
                status = MAN_AMBER1_RED2;
                setTimer(0, time_amber * 1000);
            }
            break;

        case MAN_AMBER1_RED2:
            traffic_set(1, LIGHT_YELLOW);
            traffic_set(2, LIGHT_RED);
            (void)isButtonPressed(1);
            if (timer_flag[0]) status = MAN_RED1_GREEN2;
            break;

        default:
            break;
    }

    if (status >= MAN_INIT && status < TUNING_INIT && isButtonPressed(0)) {
        status = TUNING_INIT;
    }
}
