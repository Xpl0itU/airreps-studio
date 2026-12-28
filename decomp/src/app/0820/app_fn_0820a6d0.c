/*
 * app_fn_0820A6D0 -- S865 stock function at 0x0820a6d0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. Mode 5 clears the
 * low bit of the halfword at rec + 2 when set; mode 6
 * zeroes the record's first byte and, when the masked
 * halfword at 0x142329EC + 36 has bits 1-2 set, runs
 * ext_0820a578; any other mode returns 0x03FFFFF1. The
 * taken paths return 0. a2/a3 pass through only and stay
 * neutral (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820a578(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0820a6d0(uint32_t rec, uint32_t mode, uint32_t a2, uint32_t a3)
{
    if (mode == 5) {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 2);
        if ((h & 1u) != 0) {
            h &= ~1u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 2) = (uint16_t)h;
        }
        return 0;
    }
    if (mode != 6)
        return 0x03FFFFF1u;
    *(volatile uint8_t *)(uintptr_t)rec = 0;
    uint32_t w = *(volatile uint16_t *)(0x142329ECu + 36) & 6u;
    if (w != 0)
        ext_0820a578(rec, mode, a2, w);
    return 0;
}
