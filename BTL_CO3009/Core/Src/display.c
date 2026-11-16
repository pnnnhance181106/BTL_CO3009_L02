#include "display.h"
#include "global.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

void display_env_task(void) {
    static char last[17] = "";
    char body[24];
    char line[17];

    if (env_valid) snprintf(body, sizeof(body), "T:%.1fC  H:%.0f%%", env_temp, env_humi);
    else           snprintf(body, sizeof(body), "DHT20 error");
    snprintf(line, sizeof(line), "%-16.16s", body);

    if (strcmp(line, last) != 0) {          /* chỉ ghi I2C khi nội dung đổi */
        lcd_set_cursor(1, 0);
        lcd_print_str(line);
        strcpy(last, line);
    }
}
