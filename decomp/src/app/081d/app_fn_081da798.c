/*
 * app_fn_081DA798 -- S865 stock function at 0x081da798.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It runs ext_081da740, then
 * combines the record's +4/+8/+12 words: when +8 <= +4
 * it stores (+12 + +4 - +8) at a1 and computes
 * (2 * +8 - +4); otherwise it stores (+12 + +4) at a1
 * and computes (+8 - +4). At a2 it stores the smaller of
 * that value and the ext_081da740 result. Returns the
 * ext_081da740 result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081da740(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081da798(uint32_t rec, uint32_t out1, uint32_t out2, uint32_t arg3)
{
    uint32_t w8 = *(volatile uint32_t *)(uintptr_t)(rec + 8);
    uint32_t v = ext_081da740(rec, out1, out2, arg3);
    uint32_t w4 = *(volatile uint32_t *)(uintptr_t)(rec + 4);
    uint32_t w12 = *(volatile uint32_t *)(uintptr_t)(rec + 12);
    uint32_t r3;
    if (w8 <= w4) {
        *(volatile uint32_t *)(uintptr_t)out1 = w12 + (w4 - w8);
        r3 = (w8 << 1) - w4;
    } else {
        *(volatile uint32_t *)(uintptr_t)out1 = w12 + w4;
        r3 = w8 - w4;
    }
    *(volatile uint32_t *)(uintptr_t)out2 = (r3 <= v) ? r3 : v;
    return v;
}
