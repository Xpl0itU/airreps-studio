/* PB-B2 harness stubs: recording replacements for the
 * teardown_log module's firmware boundary (pb_syslog /
 * pb_nvkey_write) and three test callbacks. Every call
 * appends one fixed 8-word record to pb_stub_log:
 *   kind 1 = syslog:   [1, tag, id, level, a0, a1, a2, 0]
 *   kind 2 = nvkey:    [2, key, len, record_word, 0,0,0,0]
 *   kind 3 = callback: [3, cb_id, event, 0,0,0,0,0]
 */
#include <stdint.h>

uint32_t pb_stub_log[8 * 512];
uint32_t pb_stub_n;

static void rec(uint32_t k, uint32_t a, uint32_t b, uint32_t c,
                uint32_t d, uint32_t e, uint32_t f)
{
    uint32_t *p = &pb_stub_log[pb_stub_n * 8];
    p[0] = k; p[1] = a; p[2] = b; p[3] = c;
    p[4] = d; p[5] = e; p[6] = f; p[7] = 0;
    pb_stub_n++;
}

void pb_syslog(uint32_t tag, uint32_t id, uint32_t level,
               uint32_t a0, uint32_t a1, uint32_t a2)
{
    rec(1, tag, id, level, a0, a1, a2);
}

int pb_nvkey_write(uint16_t key, const uint8_t *buf, uint32_t len)
{
    uint32_t w = 0;
    for (uint32_t i = 0; i < len && i < 4; i++)
        w |= ((uint32_t)buf[i]) << (8 * i);
    rec(2, key, len, w, 0, 0, 0);
    return 0;
}

__attribute__((noinline)) void pb_cb_a(uint32_t ev) { rec(3, 10, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_b(uint32_t ev) { rec(3, 20, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_c(uint32_t ev) { rec(3, 30, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_d(uint32_t ev) { rec(3, 40, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_e(uint32_t ev) { rec(3, 50, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_f(uint32_t ev) { rec(3, 60, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_g(uint32_t ev) { rec(3, 70, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_h(uint32_t ev) { rec(3, 80, ev, 0, 0, 0, 0); }
__attribute__((noinline)) void pb_cb_i(uint32_t ev) { rec(3, 90, ev, 0, 0, 0, 0); }
