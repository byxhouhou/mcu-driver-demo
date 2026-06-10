#ifndef UART_RINGBUFFER_H
#define UART_RINGBUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t *storage;
    size_t capacity;
    size_t head;
    size_t tail;
    uint32_t overflow_count;
} UartRingBuffer;

bool uart_rb_init(UartRingBuffer *rb, uint8_t *storage, size_t capacity);
bool uart_rb_push(UartRingBuffer *rb, uint8_t byte);
bool uart_rb_pop(UartRingBuffer *rb, uint8_t *byte);
bool uart_rb_peek(const UartRingBuffer *rb, size_t offset, uint8_t *byte);
size_t uart_rb_size(const UartRingBuffer *rb);
void uart_rb_clear(UartRingBuffer *rb);

#endif
