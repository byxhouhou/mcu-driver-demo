#include "can_core.h"
#include <stddef.h>

bool can_frame_valid(const CanFrame *frame)
{
    return (frame != NULL) && (frame->dlc <= 8u) &&
           ((!frame->extended && (frame->id <= 0x7FFu)) ||
            (frame->extended && (frame->id <= 0x1FFFFFFFu)));
}

void can_queue_init(CanQueue *queue)
{
    if (queue != NULL) { queue->head = 0u; queue->tail = 0u; queue->dropped = 0u; }
}

bool can_queue_push(CanQueue *queue, const CanFrame *frame)
{
    uint8_t next;
    if ((queue == NULL) || !can_frame_valid(frame)) return false;
    next = (uint8_t)((queue->head + 1u) % CAN_CORE_QUEUE_SIZE);
    if (next == queue->tail) { queue->dropped++; return false; }
    queue->items[queue->head] = *frame; queue->head = next; return true;
}

bool can_queue_pop(CanQueue *queue, CanFrame *frame)
{
    if ((queue == NULL) || (frame == NULL) || (queue->tail == queue->head)) return false;
    *frame = queue->items[queue->tail]; queue->tail = (uint8_t)((queue->tail + 1u) % CAN_CORE_QUEUE_SIZE);
    return true;
}
