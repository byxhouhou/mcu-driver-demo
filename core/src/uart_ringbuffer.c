#include "uart_ringbuffer.h"

bool uart_rb_init(UartRingBuffer *rb, uint8_t *storage, size_t capacity)
{
    if ((rb == NULL) || (storage == NULL) || (capacity < 2u)) return false;
    rb->storage = storage; rb->capacity = capacity; rb->head = 0u; rb->tail = 0u;
    rb->overflow_count = 0u;
    return true;
}

bool uart_rb_push(UartRingBuffer *rb, uint8_t byte)
{
    size_t next;
    if ((rb == NULL) || (rb->storage == NULL) || (rb->capacity < 2u)) return false;
    next = (rb->head + 1u) % rb->capacity;
    if (next == rb->tail) { rb->overflow_count++; return false; }
    rb->storage[rb->head] = byte; rb->head = next;
    return true;
}

bool uart_rb_pop(UartRingBuffer *rb, uint8_t *byte)
{
    if ((rb == NULL) || (byte == NULL) || (rb->tail == rb->head)) return false;
    *byte = rb->storage[rb->tail]; rb->tail = (rb->tail + 1u) % rb->capacity;
    return true;
}

bool uart_rb_peek(const UartRingBuffer *rb, size_t offset, uint8_t *byte)
{
    if ((rb == NULL) || (byte == NULL) || (offset >= uart_rb_size(rb))) return false;
    *byte = rb->storage[(rb->tail + offset) % rb->capacity];
    return true;
}

size_t uart_rb_size(const UartRingBuffer *rb)
{
    if ((rb == NULL) || (rb->capacity < 2u)) return 0u;
    return (rb->head >= rb->tail) ? rb->head - rb->tail : rb->capacity - rb->tail + rb->head;
}

void uart_rb_clear(UartRingBuffer *rb) { if (rb != NULL) rb->tail = rb->head; }
