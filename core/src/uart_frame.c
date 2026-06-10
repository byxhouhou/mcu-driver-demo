#include "uart_frame.h"

uint8_t uart_frame_checksum(const uint8_t *payload, size_t length)
{
    size_t i; uint8_t sum = (uint8_t)length;
    if ((payload == NULL) && (length != 0u)) return 0u;
    for (i = 0u; i < length; ++i) sum = (uint8_t)(sum + payload[i]);
    return sum;
}

UartFrameResult uart_frame_parse(UartRingBuffer *rb, uint8_t *payload,
                                 size_t capacity, size_t *length)
{
    uint8_t b, h0, h1, len, expected; size_t i;
    if ((rb == NULL) || (payload == NULL) || (length == NULL)) return UART_FRAME_INVALID_ARGUMENT;
    *length = 0u;
    while (uart_rb_size(rb) >= 2u) {
        (void)uart_rb_peek(rb, 0u, &h0); (void)uart_rb_peek(rb, 1u, &h1);
        if ((h0 == 0xAAu) && (h1 == 0x55u)) break;
        (void)uart_rb_pop(rb, &b);
    }
    if (uart_rb_size(rb) < 3u) return UART_FRAME_NONE;
    (void)uart_rb_peek(rb, 2u, &len);
    if (uart_rb_size(rb) < (size_t)len + 4u) return UART_FRAME_NONE;
    if (capacity < len) return UART_FRAME_OUTPUT_TOO_SMALL;
    (void)uart_rb_pop(rb, &b); (void)uart_rb_pop(rb, &b); (void)uart_rb_pop(rb, &len);
    for (i = 0u; i < len; ++i) (void)uart_rb_pop(rb, &payload[i]);
    (void)uart_rb_pop(rb, &expected);
    if (expected != uart_frame_checksum(payload, len)) return UART_FRAME_BAD_CHECKSUM;
    *length = len; return UART_FRAME_READY;
}
