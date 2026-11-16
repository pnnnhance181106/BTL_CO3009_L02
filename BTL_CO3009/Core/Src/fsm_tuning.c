#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"
#include <stdio.h>

#define MAX_TIME 99
#define MIN_TIME 1

static int temp_red;
static int temp_green;
static int temp_amber;

static uint8_t cur_mode = 0; /* 0: RED, 1: GREEN, 2: AMBER */
static uint8_t blink_tick  = 0;
static uint8_t blink_state = 0;

static void update_lcd_display(void) {
    char line1[32];
    char line2[32];

    if (cur_mode == 0) {
        snprintf(line1, sizeof(line1), "SET RED:   %02ds  ", temp_red);
    } else if (cur_mode == 1) {
        snprintf(line1, sizeof(line1), "SET GREEN: %02ds  ", temp_green);
    } else {
        snprintf(line1, sizeof(line1), "SET AMBER: %02ds  ", temp_amber);
    }

    // Dòng 2 hiển thị trực quan tổng quan 3 màu
    snprintf(line2, sizeof(line2), "R:%02d  G:%02d  A:%02d ", temp_red, temp_green, temp_amber);

    lcd_set_cursor(0, 0);
    lcd_print_str(line1);
    lcd_set_cursor(1, 0);
    lcd_print_str(line2);
}

void fsm_tuning_run(void) {
    // Nháy đèn màu đang chọn mỗi 500ms để quan sát trực quan
    blink_tick++;
    if (blink_tick >= 25) { // 25 x 20ms = 500ms
        blink_tick = 0;
        blink_state = !blink_state;
    }

    // 1. Khởi tạo khi mới vào TUNING
    if (status == TUNING_INIT) {
        button_clear_flags();
        temp_red   = time_red;
        temp_green = time_green;
        temp_amber = time_amber;
        cur_mode = 0; // Mặc định chỉnh Red trước
        blink_tick = 0;
        blink_state = 1;
        status = TUNING_RED;
        update_lcd_display();
        return;
    }

    if (status < TUNING_RED) return;

    // 2. Điều khiển đèn LED an toàn: Tuyến 2 luôn ĐỎ, Tuyến 1 nháy màu đang chọn
    TrafficColor_t cur_color = LIGHT_RED;
    if (cur_mode == 1) cur_color = LIGHT_GREEN;
    else if (cur_mode == 2) cur_color = LIGHT_YELLOW;

    traffic_set(1, blink_state ? cur_color : LIGHT_OFF);
    traffic_set(2, LIGHT_RED);

    // 3. Xử lý Nút 1: Chuyển màu cần chỉnh
    if (isButtonPressed(1)) {
        cur_mode = (cur_mode + 1) % 3;
        update_lcd_display();
    }

    // 4. Xử lý Nút 2 (Tăng) & Nút 3 (Giảm)
    uint8_t inc = isButtonPressed(2) || isButtonLongPressed(2);
    uint8_t dec = isButtonPressed(3) || isButtonLongPressed(3);

    if (inc) {
        if (cur_mode == 0) { // Chỉnh RED -> Tăng RED và GREEN
            if (temp_red < MAX_TIME) {
                temp_red++;
                temp_green++;
            }
        } else if (cur_mode == 1) { // Chỉnh GREEN -> Tăng GREEN và RED
            if (temp_red < MAX_TIME) {
                temp_green++;
                temp_red = temp_green + temp_amber;
            }
        } else if (cur_mode == 2) { // Chỉnh AMBER -> Tăng AMBER và RED
            if (temp_red < MAX_TIME && temp_amber < 10) { // Giới hạn vàng tối đa 10s
                temp_amber++;
                temp_red = temp_green + temp_amber;
            }
        }
        update_lcd_display();
    }

    if (dec) {
        if (cur_mode == 0) { // Chỉnh RED -> Giảm RED và GREEN
            if (temp_green > MIN_TIME) {
                temp_red--;
                temp_green--;
            }
        } else if (cur_mode == 1) { // Chỉnh GREEN
            if (temp_green > MIN_TIME) {
                temp_green--;
                temp_red = temp_green + temp_amber;
            }
        } else if (cur_mode == 2) { // Chỉnh AMBER
            if (temp_amber > MIN_TIME) {
                temp_amber--;
                temp_red = temp_green + temp_amber;
            }
        }
        update_lcd_display();
    }

    // 5. Xử lý Nút 0: Lưu giá trị và quay về chế độ AUTO
    if (isButtonPressed(0)) {
        time_red   = temp_red;
        time_green = temp_green;
        time_amber = temp_amber;
        button_clear_flags();
        status = INIT; // Chuyển về AUTO chạy chu kỳ mới
    }
}