/*
 * app_fn_0820E4D8 -- S865 stock function at 0x0820e4d8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the record at _frame + 992 is a real call buffer: it is
 * zeroed, filled by the reverse copy below and passed to
 * ext_0820e4aa. A length above 16, or a clear bit in
 * 0x10114 at the length position, returns 0; otherwise the
 * length bytes at src are copied in reverse order into the
 * record, ext_0820e4aa runs and 1 is returned. a3 is
 * unused and stays neutral (1 neutral parameter).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0820e4d8(uint32_t a0, uint32_t src, uint32_t len, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    *(uint32_t *)(_frame + 992) = 0;
    *(uint32_t *)(_frame + 996) = 0;
    *(uint32_t *)(_frame + 1000) = 0;
    *(uint32_t *)(_frame + 1004) = 0;
    if (len > 16)
        return 0;
    if (((0x00010114u >> len) & 1u) == 0)
        return 0;
    uint32_t cur = src + len;
    uint8_t *dst = _frame + 992;
    while (cur != src) {
        cur -= 1;
        *(volatile uint8_t *)dst = *(volatile uint8_t *)(uintptr_t)cur;
        dst += 1;
    }
    ext_0820e4aa(a0, (uint32_t)(uintptr_t)(_frame + 992), len, cur);
    return 1;
}
