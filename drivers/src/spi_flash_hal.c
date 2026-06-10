#include "spi_flash_hal.h"
#include "spi_flash_core.h"
#include <limits.h>
#include <stddef.h>
#define WREN 0x06u
#define RDSR 0x05u
static bool expired(uint32_t start, uint32_t timeout) { return (HAL_GetTick() - start) >= timeout; }
static HAL_StatusTypeDef cmd(SpiFlashHal *d, uint8_t c, uint32_t t) {
    HAL_StatusTypeDef s; d->cs(true); s = HAL_SPI_Transmit(d->hal, &c, 1u, t); d->cs(false); return s;
}
static HAL_StatusTypeDef ready(SpiFlashHal *d, uint32_t t) {
    uint32_t start = HAL_GetTick(); uint8_t c = RDSR, status;
    do { d->cs(true); if ((HAL_SPI_Transmit(d->hal, &c, 1u, t) != HAL_OK) ||
        (HAL_SPI_Receive(d->hal, &status, 1u, t) != HAL_OK)) { d->cs(false); return HAL_ERROR; }
        d->cs(false); if ((status & 1u) == 0u) return HAL_OK; } while (!expired(start, t));
    return HAL_TIMEOUT;
}
bool spi_flash_hal_init(SpiFlashHal *d, SPI_HandleTypeDef *h, SpiCsFn cs) {
    if ((d == NULL) || (h == NULL) || (cs == NULL)) return false;
    d->hal = h; d->cs = cs; d->done = false; d->error = false; cs(false); return true;
}
HAL_StatusTypeDef spi_flash_hal_read_id(SpiFlashHal *d, uint8_t id[3], uint32_t t) {
    uint8_t c = 0x9Fu; HAL_StatusTypeDef s; if ((d == NULL) || (id == NULL) || (t == 0u)) return HAL_ERROR;
    d->cs(true); s = HAL_SPI_Transmit(d->hal, &c, 1u, t); if (s == HAL_OK) s = HAL_SPI_Receive(d->hal, id, 3u, t); d->cs(false); return s;
}
HAL_StatusTypeDef spi_flash_hal_read(SpiFlashHal *d, uint32_t a, uint8_t *p, size_t n, uint32_t t) {
    uint8_t h[4]; HAL_StatusTypeDef s; if ((d == NULL) || (p == NULL) || (n == 0u) || (n > UINT16_MAX) || (t == 0u) || !spi_flash_build_address_command(0x03u, a, h)) return HAL_ERROR;
    d->cs(true); s = HAL_SPI_Transmit(d->hal, h, 4u, t); if (s == HAL_OK) s = HAL_SPI_Receive(d->hal, p, (uint16_t)n, t); d->cs(false); return s;
}
HAL_StatusTypeDef spi_flash_hal_page_write(SpiFlashHal *d, uint32_t a, const uint8_t *p, size_t n, uint32_t t) {
    uint8_t h[4]; HAL_StatusTypeDef s; if ((d == NULL) || (p == NULL) || (t == 0u) || !spi_flash_page_write_valid(a, n) || !spi_flash_build_address_command(0x02u, a, h)) return HAL_ERROR;
    if (cmd(d, WREN, t) != HAL_OK) return HAL_ERROR;
    d->cs(true);
    s = HAL_SPI_Transmit(d->hal, h, 4u, t);
    if (s == HAL_OK) s = HAL_SPI_Transmit(d->hal, p, (uint16_t)n, t);
    d->cs(false);
    return (s == HAL_OK) ? ready(d, t) : s;
}
HAL_StatusTypeDef spi_flash_hal_dma(SpiFlashHal *d, const uint8_t *tx, uint8_t *rx, size_t n, uint32_t t) {
    uint32_t start; if ((d == NULL) || (tx == NULL) || (rx == NULL) || (n == 0u) || (n > UINT16_MAX) || (t == 0u)) return HAL_ERROR;
    d->done = false; d->error = false; d->cs(true); if (HAL_SPI_TransmitReceive_DMA(d->hal, tx, rx, (uint16_t)n) != HAL_OK) { d->cs(false); return HAL_ERROR; }
    start = HAL_GetTick(); while (!d->done && !d->error) if (expired(start, t)) { d->cs(false); return HAL_TIMEOUT; }
    d->cs(false); return d->error ? HAL_ERROR : HAL_OK;
}
void spi_flash_hal_dma_complete_isr(SpiFlashHal *d) { if (d != NULL) d->done = true; }
void spi_flash_hal_dma_error_isr(SpiFlashHal *d) { if (d != NULL) d->error = true; }
