/*
 * app_fn_081D029C -- S865 stock function at 0x081d029c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the entry values spilled at _frame + 1008/+1012 are a
 * real call buffer: the +1012 slot address is passed to
 * ext_08309fb0 and the slot is reloaded afterwards. A
 * one-shot hardware init: if the flag byte at 0x14209799
 * is already set it submits through ext_0830a390 and
 * returns 0xFFFFFFFA; otherwise it sets the flag, runs
 * ext_0830a390 / ext_08308fa0, zeroes the register
 * windows at 0xE0180000 (+44), 0x04024550 and 0x04024554,
 * then runs 16 passes zeroing word pairs at
 * 0xE0190000 + 4k (+64) and 0x04024558 + 8k, returning 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308fa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d029c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = arg0;
    *(uint32_t *)(_frame + 1012) = arg1;

    ext_08309fb0((uint32_t)(uintptr_t)(_frame + 1008) + 4u, arg1, arg2, arg3);
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x14209799u;
    if (flag != 0) {
        ext_0830a390(*(uint32_t *)(_frame + 1012), arg1, flag, 0x14209799u);
        return ~5u;
    }
    *(volatile uint8_t *)(uintptr_t)0x14209799u = 1;
    uint32_t v = ext_0830a390(*(uint32_t *)(_frame + 1012), arg1, 1,
                              0x14209799u);
    ext_08308fa0(v, arg1, 1, 0x14209799u);
    *(volatile uint32_t *)(uintptr_t)0xE0180000u = 0;
    *(volatile uint32_t *)(uintptr_t)(0xE0180000u + 44) = 0;
    *(volatile uint32_t *)(uintptr_t)0x04024550u = 0;
    *(volatile uint32_t *)(uintptr_t)0x04024554u = 0;
    uint32_t r2 = 0x04024558u;
    for (uint32_t k = 0; k != 0x10u; k++) {
        r2 += 8;
        uint32_t addr = (k << 2) + 0xE0190000u;
        *(volatile uint32_t *)(uintptr_t)addr = 0;
        *(volatile uint32_t *)(uintptr_t)(addr + 64) = 0;
        *(volatile uint32_t *)(uintptr_t)(r2 - 8) = 0;
        *(volatile uint32_t *)(uintptr_t)(r2 - 4) = 0;
    }
    return 0;
}
