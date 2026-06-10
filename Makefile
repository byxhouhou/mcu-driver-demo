CC ?= gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic
CORE_INC := -Icore/include
CORE_SRC := core/src/uart_ringbuffer.c core/src/uart_frame.c core/src/spi_flash_core.c \
	core/src/i2c_recovery_core.c core/src/can_core.c
DRIVER_INC := -Idrivers/include
DRIVER_SRC := drivers/src/uart_hal.c drivers/src/spi_flash_hal.c drivers/src/i2c_hal.c drivers/src/can_hal.c
BUILD := build
TEST_BIN := $(BUILD)/test_core.exe

.PHONY: test check-drivers clean

test: $(TEST_BIN)
	$(TEST_BIN)

$(TEST_BIN): tests/test_core.c $(CORE_SRC)
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(CORE_INC) $^ -o $@

check-drivers:
	$(CC) $(CFLAGS) $(CORE_INC) $(DRIVER_INC) -fsyntax-only $(DRIVER_SRC)

clean:
	rm -rf $(BUILD)
