#include "can_core.h"
#include "i2c_recovery_core.h"
#include "spi_flash_core.h"
#include "uart_frame.h"
#include "uart_ringbuffer.h"
#include <stdio.h>
#include <string.h>

static int failures;
#define CHECK(x) do { if (!(x)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); failures++; } } while (0)

static void test_uart(void)
{
    uint8_t storage[16], out[8], frame[] = {0x00u, 0xAAu, 0x55u, 3u, 1u, 2u, 3u, 9u};
    UartRingBuffer rb; size_t i, n;
    CHECK(uart_rb_init(&rb, storage, sizeof(storage)));
    for (i = 0u; i < sizeof(frame); ++i) CHECK(uart_rb_push(&rb, frame[i]));
    CHECK(uart_frame_parse(&rb, out, sizeof(out), &n) == UART_FRAME_READY);
    CHECK((n == 3u) && (memcmp(out, "\x01\x02\x03", 3u) == 0));
    CHECK(uart_rb_size(&rb) == 0u);
    CHECK(uart_frame_checksum(out, n) == 9u);
}

static void test_spi(void)
{
    uint8_t command[4];
    CHECK(spi_flash_page_write_valid(0x100u, 256u));
    CHECK(!spi_flash_page_write_valid(0x1F0u, 32u));
    CHECK(!spi_flash_page_write_valid(0x1000000u, 1u));
    CHECK(spi_flash_build_address_command(0x03u, 0x123456u, command));
    CHECK((command[0] == 0x03u) && (command[1] == 0x12u) &&
          (command[2] == 0x34u) && (command[3] == 0x56u));
}

typedef struct { bool scl; bool sda; unsigned rising_edges; unsigned reads; } FakeI2c;
static void set_scl(void *p, bool high) {
    FakeI2c *f = p; if (high && !f->scl) f->rising_edges++; f->scl = high;
}
static void set_sda(void *p, bool high) { ((FakeI2c *)p)->sda = high; }
static bool read_scl(void *p) { return ((FakeI2c *)p)->scl; }
static bool read_sda(void *p) {
    FakeI2c *f = p; f->reads++; return f->rising_edges >= 3u;
}
static void delay_us(void *p, uint32_t us) { (void)p; (void)us; }
static void test_i2c(void)
{
    FakeI2c fake = {false, false, 0u, 0u};
    I2cRecoveryIo io = {&fake, set_scl, set_sda, read_scl, read_sda, delay_us};
    CHECK(i2c_recovery_run(&io) == I2C_RECOVERY_OK);
    CHECK(fake.rising_edges == 3u);
    CHECK(fake.scl && fake.sda);
}

static void test_can(void)
{
    CanQueue q; CanFrame in = {0x123u, false, false, 2u, {0xAAu, 0x55u}}, out;
    unsigned i;
    can_queue_init(&q); CHECK(can_frame_valid(&in)); CHECK(can_queue_push(&q, &in));
    CHECK(can_queue_pop(&q, &out)); CHECK(out.id == in.id && out.data[1] == 0x55u);
    in.id = 0x800u; CHECK(!can_frame_valid(&in)); in.id = 1u;
    for (i = 0u; i < CAN_CORE_QUEUE_SIZE - 1u; ++i) CHECK(can_queue_push(&q, &in));
    CHECK(!can_queue_push(&q, &in)); CHECK(q.dropped == 1u);
}

int main(void)
{
    test_uart(); test_spi(); test_i2c(); test_can();
    if (failures != 0) { printf("%d test(s) failed\n", failures); return 1; }
    printf("All core tests passed\n"); return 0;
}
