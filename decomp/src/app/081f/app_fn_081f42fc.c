/*
 * app_fn_081F42FC -- S865 stock function at 0x081f42fc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the 20-byte table copied from 0x0830A538 to
 * _frame + 988 is read back by index within the call.
 * An index above 4 returns the first table word; otherwise
 * the indexed word and the record's bytes at +2/+3 are
 * loaded (their register results are not returned) and
 * a0 is returned. a2/a3 are unused and stay neutral
 * (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_081f42fc(uint32_t rec, uint32_t index, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    const uint32_t *table = (const uint32_t *)(uintptr_t)0x0830A538u;
    *(uint32_t *)(_frame + 988) = *(volatile const uint32_t *)(table + 0);
    *(uint32_t *)(_frame + 992) = *(volatile const uint32_t *)(table + 1);
    *(uint32_t *)(_frame + 996) = *(volatile const uint32_t *)(table + 2);
    *(uint32_t *)(_frame + 1000) = *(volatile const uint32_t *)(table + 3);
    *(uint32_t *)(_frame + 1004) = *(volatile const uint32_t *)(table + 4);
    if (index > 4)
        return *(volatile const uint32_t *)(table + 0);
    uint32_t word = *(volatile uint32_t *)(_frame + 988 + (index << 2));
    uint32_t lo = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 2);
    uint32_t hi = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 3);
    uint32_t pair = (lo + (hi << 8)) & 0xFFFFu;
    (void)word; (void)pair;
    return rec;
}
