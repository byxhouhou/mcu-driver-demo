#ifndef UART_HAL_H
#define UART_HAL_H
#include "mcu_hal_compat.h"
#include "uart_ringbuffer.h"
typedef struct { UART_HandleTypeDef *hal; UartRingBuffer *rx; uint8_t byte; uint32_t dropped; } UartHal;
bool uart_hal_start(UartHal *driver, UART_HandleTypeDef *hal, UartRingBuffer *rx);
void uart_hal_rx_complete_isr(UartHal *driver);
#endif
