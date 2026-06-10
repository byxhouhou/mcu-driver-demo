#include "i2c_hal.h"
#include <limits.h>
#include <stddef.h>
#define WRITE_MAX 32u
HAL_StatusTypeDef i2c_hal_write_register(I2C_HandleTypeDef *h, uint8_t address, uint8_t reg,
                                         const uint8_t *data, size_t n, uint32_t timeout)
{
    uint8_t buffer[WRITE_MAX + 1u]; size_t i;
    if ((h == NULL) || (data == NULL) || (address > 0x7Fu) || (n == 0u) || (n > WRITE_MAX) || (timeout == 0u)) return HAL_ERROR;
    buffer[0] = reg; for (i = 0u; i < n; ++i) buffer[i + 1u] = data[i];
    return HAL_I2C_Master_Transmit(h, (uint16_t)(address << 1), buffer, (uint16_t)(n + 1u), timeout);
}
HAL_StatusTypeDef i2c_hal_read_register(I2C_HandleTypeDef *h, uint8_t address, uint8_t reg,
                                        uint8_t *data, size_t n, uint32_t timeout)
{
    if ((h == NULL) || (data == NULL) || (address > 0x7Fu) || (n == 0u) || (n > UINT16_MAX) || (timeout == 0u)) return HAL_ERROR;
    return HAL_I2C_Mem_Read(h, (uint16_t)(address << 1), reg, I2C_MEMADD_SIZE_8BIT, data, (uint16_t)n, timeout);
}
I2cRecoveryResult i2c_hal_recover(const I2cHalRecovery *r)
{
    I2cRecoveryResult result;
    if ((r == NULL) || (r->enter_gpio_open_drain == NULL) || (r->restore_i2c_alternate_function == NULL))
        return I2C_RECOVERY_INVALID_ARGUMENT;
    r->enter_gpio_open_drain(r->io.context); result = i2c_recovery_run(&r->io);
    r->restore_i2c_alternate_function(r->io.context); return result;
}
