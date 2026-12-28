/*
 * app_fn_08343024 -- S865 stock function at 0x08343024.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * _frame + 1004 is passed by pointer to ext_08342dd8 and
 * re-read after the call. An index above 28 returns ~1.
 * Otherwise the bit (1 << (index & 31)) is written at
 * slot + 232 and slot + 48 of the table slot selected by
 * index >> 5 from the base at 0x040243CC, with
 * ext_08342dd8, ext_08366048, ext_08342fb8 and
 * ext_08342e1c calls around the writes; 0 is returned.
 * a1/a2 pass through only and stay neutral; a3 is unused
 * (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342dd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08342e1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08342fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366048(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08343024(uint32_t index, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    *(uint32_t *)(_frame + 1000) = index;
    *(uint32_t *)(_frame + 1004) = a1;
    if (index > 28)
        return ~1u;
    uint32_t lo = index & 0x1Fu;
    uint32_t hi = index >> 5;
    uint32_t mask = 1u << lo;
    ext_08342dd8((uint32_t)(uintptr_t)(_frame + 1004), a1, a2, lo);
    uint32_t slot = *(volatile uint32_t *)(0x040243CCu) + (hi << 2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 232) = mask;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 48) = mask;
    ext_08366048(0x11u, a1, a2, slot);
    ext_08342fb8(index, a1, a2, slot);
    uint32_t v = *(volatile uint32_t *)(_frame + 1004);
    ext_08342e1c(v, a1, a2, slot);
    return 0;
}
