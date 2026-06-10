#ifndef SPI_FLASH_CORE_H
#define SPI_FLASH_CORE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SPI_FLASH_PAGE_SIZE 256u

bool spi_flash_address_valid(uint32_t address);
bool spi_flash_page_write_valid(uint32_t address, size_t length);
bool spi_flash_build_address_command(uint8_t command, uint32_t address, uint8_t out[4]);

#endif
