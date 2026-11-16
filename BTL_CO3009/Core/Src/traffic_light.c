#include "traffic_light.h"
#include "main.h"

void traffic_set(uint8_t way, TrafficColor_t color) {
    GPIO_PinState bitA = GPIO_PIN_RESET;
    GPIO_PinState bitB = GPIO_PIN_RESET;

    switch (color) {
        case LIGHT_OFF:    bitA = GPIO_PIN_RESET; bitB = GPIO_PIN_RESET; break; // (0, 0) là TẮT
        case LIGHT_YELLOW: bitA = GPIO_PIN_RESET; bitB = GPIO_PIN_SET;   break; // (0, 1) là VÀNG
        case LIGHT_GREEN:  bitA = GPIO_PIN_SET;   bitB = GPIO_PIN_RESET; break; // (1, 0) là XANH
        case LIGHT_RED:    bitA = GPIO_PIN_SET;   bitB = GPIO_PIN_SET;   break; // (1, 1) là ĐỎ
        default: break;
    }

    if (way == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, bitA);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, bitB);
    } else if (way == 2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, bitA);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, bitB);
    }
}
