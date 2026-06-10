#ifndef I2C_HAL_H
#define I2C_HAL_H
#include "i2c_recovery_core.h"
#include "mcu_hal_compat.h"
#include <stddef.h>
typedef struct {
    I2cRecoveryIo io;
    void (*enter_gpio_open_drain)(void *context);
    void (*restore_i2c_alternate_function)(void *context);
} I2cHalRecovery;
HAL_StatusTypeDef i2c_hal_write_register(I2C_HandleTypeDef *, uint8_t, uint8_t, const uint8_t *, size_t, uint32_t);
HAL_StatusTypeDef i2c_hal_read_register(I2C_HandleTypeDef *, uint8_t, uint8_t, uint8_t *, size_t, uint32_t);
I2cRecoveryResult i2c_hal_recover(const I2cHalRecovery *);
#endif
