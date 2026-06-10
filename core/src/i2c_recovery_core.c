#include "i2c_recovery_core.h"
#include <stddef.h>

I2cRecoveryResult i2c_recovery_run(const I2cRecoveryIo *io)
{
    uint32_t pulse;
    if ((io == NULL) || (io->set_scl == NULL) || (io->set_sda == NULL) ||
        (io->read_scl == NULL) || (io->read_sda == NULL) || (io->delay_us == NULL))
        return I2C_RECOVERY_INVALID_ARGUMENT;
    io->set_sda(io->context, true); io->set_scl(io->context, true); io->delay_us(io->context, 5u);
    for (pulse = 0u; (pulse < 9u) && !io->read_sda(io->context); ++pulse) {
        io->set_scl(io->context, false); io->delay_us(io->context, 5u);
        io->set_scl(io->context, true); io->delay_us(io->context, 5u);
        if (!io->read_scl(io->context)) return I2C_RECOVERY_STUCK;
    }
    if (!io->read_sda(io->context)) return I2C_RECOVERY_STUCK;
    io->set_sda(io->context, false); io->delay_us(io->context, 5u);
    io->set_scl(io->context, true); io->delay_us(io->context, 5u);
    io->set_sda(io->context, true); io->delay_us(io->context, 5u);
    return I2C_RECOVERY_OK;
}
