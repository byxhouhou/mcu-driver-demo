#ifndef SPI_FLASH_HAL_H
#define SPI_FLASH_HAL_H
#include "mcu_hal_compat.h"
#include <stdbool.h>
#include <stddef.h>
typedef void (*SpiCsFn)(bool asserted);
typedef struct { SPI_HandleTypeDef *hal; SpiCsFn cs; volatile bool done; volatile bool error; } SpiFlashHal;
bool spi_flash_hal_init(SpiFlashHal *, SPI_HandleTypeDef *, SpiCsFn);
HAL_StatusTypeDef spi_flash_hal_read_id(SpiFlashHal *, uint8_t id[3], uint32_t timeout);
HAL_StatusTypeDef spi_flash_hal_read(SpiFlashHal *, uint32_t address, uint8_t *, size_t, uint32_t);
HAL_StatusTypeDef spi_flash_hal_page_write(SpiFlashHal *, uint32_t address, const uint8_t *, size_t, uint32_t);
HAL_StatusTypeDef spi_flash_hal_dma(SpiFlashHal *, const uint8_t *, uint8_t *, size_t, uint32_t);
void spi_flash_hal_dma_complete_isr(SpiFlashHal *);
void spi_flash_hal_dma_error_isr(SpiFlashHal *);
#endif
