/*
 * app_fn_0820E03C -- S865 stock function at 0x0820e03c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the block at _frame + 976 is a real call buffer: it
 * carries the a2 / 0x4E2 quotient (shifted) and remainder,
 * the record's head word and +4 halfword, and two zero
 * words, and its address is passed to ext_08281dac and
 * ext_082e6876. A failed ext_081fdb34 probe or a null
 * record returns 0x03FFFFF1; a nonzero a1 submits the
 * record directly through ext_082e6876 and returns 0; the
 * full path runs the ext_081fda92 / ext_08281dac /
 * ext_082e6876 chain, logs the assembled block through
 * ext_08309260 and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fda92(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281dac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6876(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t fn_0820e03c(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t r = ext_081fdb34(rec, arg1, arg2, arg3);
    if (r == 0 || rec == 0)
        return 0x03FFFFF1u;
    uint32_t quot = arg2 / 0x4E2u;
    uint32_t rem = arg2 - 0x4E2u * quot;
    *(uint32_t *)(_frame + 992) = quot << 2;
    *(uint16_t *)(_frame + 996) = (uint16_t)rem;
    if (arg1 != 0) {
        ext_082e6876(rec, arg1, (uint32_t)(uintptr_t)(_frame + 976) + 0x10u, 0);
        return 0;
    }
    r = ext_081fda92(r, quot << 2, 0x4E2u, rem);
    *(uint32_t *)(_frame + 1000) = arg1;
    *(uint32_t *)(_frame + 1004) = arg1;
    r = ext_08281dac(r, (uint32_t)(uintptr_t)(_frame + 976) + 0x18u, 0x4E2u, rem);
    ext_082e6876(rec, (uint32_t)(uintptr_t)(_frame + 976) + 0x18u,
                 (uint32_t)(uintptr_t)(_frame + 976) + 0x10u, arg1);
    *(uint32_t *)(_frame + 988) =
        *(volatile uint16_t *)(uintptr_t)(rec + 4);
    uint32_t head = *(volatile uint32_t *)(uintptr_t)rec;
    *(uint32_t *)(_frame + 980) = arg2;
    *(uint32_t *)(_frame + 984) = head;
    *(uint32_t *)(_frame + 976) = *(uint16_t *)(_frame + 1004);
    ext_08309260(0x08339484u, 0x06071AC3u, 5, *(uint32_t *)(_frame + 1000));
    return 0;
}
