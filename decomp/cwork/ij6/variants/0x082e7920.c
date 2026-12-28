/*
 * app_fn_082E7920 -- S865 stock function at 0x082e7920.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. The loop fills 256
 * bytes at the table pointer, each byte derived from its
 * index by the shift/xor chain below; every conditional
 * step keys on the exact value the render's flags held
 * (the unmasked shift result, or the 0x80 bit of the named
 * operand). The render's initial y = index & 0x80 is dead
 * (overwritten by the first conditional select) and the
 * r5 bit extract is likewise unused. a1..a3 are unused
 * and stay neutral (3 neutral parameters).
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
uint32_t fn_082e7920(uint32_t table, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t x = i & 0xFFu;
        uint32_t s = x << 1;
        x = s & 0xFFu;
        uint32_t z = (s != 0) ? 0x74u : 0x00u;
        uint32_t y = (s != 0) ? 0x4Eu : 0x3Au;
        s = x << 1;
        if (s == 0) y = z;
        x = s & 0xFFu;
        z = y ^ 0x1Du;
        if ((x & 0x80u) != 0) y = z;
        x = (x << 1) & 0xFFu;
        y = y << 1;
        z = y ^ 0x1Du;
        if ((x & 0x80u) != 0) y = z;
        x = (x << 1) & 0xFFu;
        z = (y << 1) & 0xFFu;
        y = y ^ x;
        if ((y & 0x80u) != 0) z = z ^ 0x1Du;
        x = (x << 1) & 0xFFu;
        y = (z << 1) & 0xFFu;
        z = z ^ x;
        if ((z & 0x80u) != 0) y = y ^ 0x1Du;
        x = (x << 1) & 0xFFu;
        z = (y << 1) & 0xFFu;
        y = y ^ x;
        if ((y & 0x80u) != 0) z = z ^ 0x1Du;
        y = (z << 1) & 0xFFu;
        z = z ^ (x << 1);
        if ((z & 0x80u) != 0) y = y ^ 0x1Du;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)table + i) = (uint8_t)y;
    }
    return table;
}
