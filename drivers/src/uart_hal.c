#include "uart_hal.h"
#include <stddef.h>
bool uart_hal_start(UartHal *d, UART_HandleTypeDef *hal, UartRingBuffer *rx)
{
    if ((d == NULL) || (hal == NULL) || (rx == NULL)) return false;
    d->hal = hal; d->rx = rx; d->dropped = 0u;
    return HAL_UART_Receive_IT(hal, &d->byte, 1u) == HAL_OK;
}
void uart_hal_rx_complete_isr(UartHal *d)
{
    if ((d == NULL) || (d->hal == NULL) || (d->rx == NULL)) return;
    if (!uart_rb_push(d->rx, d->byte)) d->dropped++;
    (void)HAL_UART_Receive_IT(d->hal, &d->byte, 1u);
}
