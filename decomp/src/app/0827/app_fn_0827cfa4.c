/*
 * app_fn_0827CFA4 -- S865 stock function at 0x0827cfa4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. When
 * ext_0827cf8c returns 0x03FFFFF2, bit 6 of the halfword
 * at rec + 64 is set, and unless bit 8 of that halfword
 * is set the word 0x0827D9B9 is stamped at rec + 8 and
 * ext_08281bd8 runs; the ext_0827cf8c result is returned
 * either way. a1..a3 pass through only and stay neutral
 * (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827cf8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281bd8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0827cfa4(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r = ext_0827cf8c(rec, a1, a2, a3);
    if (r == 0x03FFFFF2u) {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 64);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 64) = (uint16_t)(h | 0x40u);
        if ((h & 0x100u) == 0) {
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 8) = 0x0827D9B9u;
            ext_08281bd8(h << 0x17u, a1, h | 0x40u, 0x0827D9B9u);
        }
    }
    return r;
}
