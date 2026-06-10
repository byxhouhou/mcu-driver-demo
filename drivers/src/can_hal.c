#include "can_hal.h"
#include <stddef.h>
bool can_hal_init(CanHal *d, CAN_HandleTypeDef *h, uint16_t id, uint16_t mask)
{
    CAN_FilterTypeDef f = {0};
    if ((d == NULL) || (h == NULL) || (id > 0x7FFu) || (mask > 0x7FFu)) return false;
    d->hal = h; can_queue_init(&d->rx);
    f.FilterIdHigh = (uint32_t)id << 5; f.FilterIdLow = CAN_ID_STD;
    f.FilterMaskIdHigh = (uint32_t)mask << 5; f.FilterMaskIdLow = CAN_ID_EXT;
    f.FilterFIFOAssignment = CAN_FILTER_FIFO0; f.FilterMode = CAN_FILTERMODE_IDMASK;
    f.FilterScale = CAN_FILTERSCALE_32BIT; f.FilterActivation = ENABLE;
    return (HAL_CAN_ConfigFilter(h, &f) == HAL_OK) && (HAL_CAN_Start(h) == HAL_OK) &&
           (HAL_CAN_ActivateNotification(h, CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_BUSOFF | CAN_IT_ERROR) == HAL_OK);
}
HAL_StatusTypeDef can_hal_send(CanHal *d, const CanFrame *frame, uint32_t timeout)
{
    CAN_TxHeaderTypeDef h = {0}; uint32_t mailbox, start; HAL_StatusTypeDef status;
    if ((d == NULL) || (d->hal == NULL) || !can_frame_valid(frame) || (timeout == 0u)) return HAL_ERROR;
    h.IDE = frame->extended ? CAN_ID_EXT : CAN_ID_STD; h.RTR = frame->remote ? CAN_RTR_REMOTE : CAN_RTR_DATA;
    h.DLC = frame->dlc; h.StdId = frame->extended ? 0u : frame->id; h.ExtId = frame->extended ? frame->id : 0u;
    start = HAL_GetTick(); do { status = HAL_CAN_AddTxMessage(d->hal, &h, frame->data, &mailbox);
        if (status != HAL_BUSY) return status; } while ((HAL_GetTick() - start) < timeout);
    return HAL_TIMEOUT;
}
void can_hal_rx_fifo0_isr(CanHal *d)
{
    CAN_RxHeaderTypeDef h = {0}; CanFrame f = {0}; uint8_t i;
    if ((d == NULL) || (d->hal == NULL) || (HAL_CAN_GetRxMessage(d->hal, CAN_RX_FIFO0, &h, f.data) != HAL_OK)) return;
    f.extended = h.IDE == CAN_ID_EXT; f.remote = h.RTR == CAN_RTR_REMOTE;
    f.id = f.extended ? h.ExtId : h.StdId; f.dlc = (h.DLC <= 8u) ? (uint8_t)h.DLC : 8u;
    for (i = f.dlc; i < 8u; ++i) f.data[i] = 0u;
    (void)can_queue_push(&d->rx, &f);
}
