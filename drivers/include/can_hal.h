#ifndef CAN_HAL_H
#define CAN_HAL_H
#include "can_core.h"
#include "mcu_hal_compat.h"
typedef struct { CAN_HandleTypeDef *hal; CanQueue rx; } CanHal;
bool can_hal_init(CanHal *, CAN_HandleTypeDef *, uint16_t accepted_std_id, uint16_t mask);
HAL_StatusTypeDef can_hal_send(CanHal *, const CanFrame *, uint32_t timeout);
void can_hal_rx_fifo0_isr(CanHal *);
#endif
