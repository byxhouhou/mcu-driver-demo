#include "spi_flash_core.h"

bool spi_flash_address_valid(uint32_t address) { return address <= 0xFFFFFFu; }

bool spi_flash_page_write_valid(uint32_t address, size_t length)
{
    return spi_flash_address_valid(address) && (length > 0u) && (length <= SPI_FLASH_PAGE_SIZE) &&
           (((address & (SPI_FLASH_PAGE_SIZE - 1u)) + length) <= SPI_FLASH_PAGE_SIZE);
}

bool spi_flash_build_address_command(uint8_t command, uint32_t address, uint8_t out[4])
{
    if ((out == NULL) || !spi_flash_address_valid(address)) return false;
    out[0] = command; out[1] = (uint8_t)(address >> 16); out[2] = (uint8_t)(address >> 8);
    out[3] = (uint8_t)address; return true;
}
