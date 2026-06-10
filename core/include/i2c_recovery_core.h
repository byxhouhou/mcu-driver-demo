#ifndef I2C_RECOVERY_CORE_H
#define I2C_RECOVERY_CORE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    void *context;
    void (*set_scl)(void *context, bool high);
    void (*set_sda)(void *context, bool high);
    bool (*read_scl)(void *context);
    bool (*read_sda)(void *context);
    void (*delay_us)(void *context, uint32_t us);
} I2cRecoveryIo;

typedef enum { I2C_RECOVERY_OK = 0, I2C_RECOVERY_INVALID_ARGUMENT, I2C_RECOVERY_STUCK } I2cRecoveryResult;

I2cRecoveryResult i2c_recovery_run(const I2cRecoveryIo *io);

#endif
