#include "mlog.h"
#include <stdio.h>
#include <string.h>

static char captured[128];
static unsigned count;

static void capture(const char *buf, uint16_t len, mlog_level_t level, void *ctx)
{
    (void)level;
    (void)ctx;
    if (len < sizeof(captured)) {
        memcpy(captured, buf, len);
        captured[len] = '\0';
    }
    ++count;
}

int main(void)
{
    mlog_t log;
    const uint8_t bytes[] = { 0xABu, 0xCDu, 0xEFu };
    mlog_backend_t backend = { .write = capture, .ctx = NULL, .level = MLOG_TRACE, .color = false };
#if MLOG_BUF_SIZE == 3
    const char *expected = "[D] HEX: AB\n";
#elif MLOG_BUF_SIZE == 6
    const char *expected = "[D] HEX: AB CD\n";
#else
#error "This test is for the small buffer configurations only"
#endif
    mlog_init(&log);
    if (mlog_add_backend(&log, &backend) < 0) return 1;
    mlog_hexdump(&log, MLOG_DEBUG, "HEX", bytes, (uint16_t)sizeof(bytes));
    if (count != 1u || strcmp(captured, expected) != 0) {
        fprintf(stderr, "expected: %sactual: %s", expected, captured);
        return 1;
    }
    return 0;
}
