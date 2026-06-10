#ifndef UART_FRAME_H
#define UART_FRAME_H

#include "uart_ringbuffer.h"

typedef enum {
    UART_FRAME_NONE = 0, UART_FRAME_READY, UART_FRAME_BAD_CHECKSUM,
    UART_FRAME_OUTPUT_TOO_SMALL, UART_FRAME_INVALID_ARGUMENT
} UartFrameResult;

uint8_t uart_frame_checksum(const uint8_t *payload, size_t length);
UartFrameResult uart_frame_parse(UartRingBuffer *rb, uint8_t *payload,
                                 size_t capacity, size_t *length);

#endif
