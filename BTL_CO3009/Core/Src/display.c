#include "display.h"
#include "global.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

static uint8_t force_update = 0;

void display_env_invalidate(void) {
    force_update = 1;
}

void display_env_task(void) {
    static char last[17] = "";
    char body[24];
    char line[17];

    if (status >= TUNING_INIT) {
        force_update = 1;
        return;
    }

    if (env_valid) snprintf(body, sizeof(body), "T:%.1fC  H:%.0f%%", env_temp, env_humi);
    else           snprintf(body, sizeof(body), "DHT20 error");
    snprintf(line, sizeof(line), "%-16.16s", body);

    if (force_update || strcmp(line, last) != 0) {
        lcd_set_cursor(1, 0);
        lcd_print_str(line);
        strcpy(last, line);
        force_update = 0;
    }
}
