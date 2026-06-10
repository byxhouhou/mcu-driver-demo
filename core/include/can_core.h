#ifndef CAN_CORE_H
#define CAN_CORE_H

#include <stdbool.h>
#include <stdint.h>

#define CAN_CORE_QUEUE_SIZE 8u

typedef struct { uint32_t id; bool extended; bool remote; uint8_t dlc; uint8_t data[8]; } CanFrame;
typedef struct { CanFrame items[CAN_CORE_QUEUE_SIZE]; uint8_t head; uint8_t tail; uint32_t dropped; } CanQueue;

bool can_frame_valid(const CanFrame *frame);
void can_queue_init(CanQueue *queue);
bool can_queue_push(CanQueue *queue, const CanFrame *frame);
bool can_queue_pop(CanQueue *queue, CanFrame *frame);

#endif
