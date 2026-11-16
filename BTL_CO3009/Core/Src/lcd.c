#include "lcd.h"
#include "main.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_I2C_TIMEOUT 10   /* ms - ngắn để lỗi bus không làm đứng scheduler */

static HAL_StatusTypeDef lcd_send_cmd(char cmd) {
    char data_u = (cmd & 0xF0);
    char data_l = ((cmd << 4) & 0xF0);
    uint8_t data_t[4] = {
        data_u | 0x0C, /* en=1, rs=0, backlight=1 */
        data_u | 0x08, /* en=0, rs=0, backlight=1 */
        data_l | 0x0C,
        data_l | 0x08
    };
    return HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, data_t, 4, LCD_I2C_TIMEOUT);
}

static HAL_StatusTypeDef lcd_send_data(char data) {
    char data_u = (data & 0xF0);
    char data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4] = {
        data_u | 0x0D, /* en=1, rs=1, backlight=1 */
        data_u | 0x09, /* en=0, rs=1, backlight=1 */
        data_l | 0x0D,
        data_l | 0x09
    };
    return HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, data_t, 4, LCD_I2C_TIMEOUT);
}

static void lcd_write_nibble(char nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | (rs ? 0x01 : 0x00) | 0x08; // backlight on
    uint8_t data_t[2] = { data | 0x04, data }; // xung EN (High -> Low)
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, data_t, 2, LCD_I2C_TIMEOUT);
}

void lcd_init(void) {
    HAL_Delay(50);
    // Giai đoạn reset chế độ 8-bit về 4-bit: chỉ gửi nửa byte cao
    lcd_write_nibble(0x30, 0); HAL_Delay(5);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x20, 0); HAL_Delay(10); // Vào chế độ 4-bit thành công!

    // Từ đây gửi lệnh đầy đủ 2 nibbles
    lcd_send_cmd(0x28); /* 4-bit, 2 dòng, font 5x8 */
    HAL_Delay(1);
    lcd_send_cmd(0x08); /* Tắt hiển thị */
    HAL_Delay(1);
    lcd_send_cmd(0x01); /* Xóa màn hình */
    HAL_Delay(5);
    lcd_send_cmd(0x06); /* Tự động dịch con trỏ */
    HAL_Delay(1);
    lcd_send_cmd(0x0C); /* Bật hiển thị, tắt con trỏ */
    HAL_Delay(5);
}

/* Lệnh xóa cần ~2 ms: KHÔNG gọi trong task, hãy ghi đè bằng chuỗi 16 ký tự. */
void lcd_clear(void) {
    lcd_send_cmd(0x01);
    HAL_Delay(2);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print_str(const char *str) {
    while (*str) {
        if (lcd_send_data(*str++) != HAL_OK) return;   /* lỗi bus: dừng, tránh block lâu */
    }
}

void lcd_print_num(int num) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", num);
    lcd_print_str(buf);
}
