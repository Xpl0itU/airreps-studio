/*
 * app_fn_08361094 -- S865 stock function at 0x08361094.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render has no frame use beyond the
 * standard prologue. The value is encoded into two bytes
 * at out: up to 0x3BFC3 it is divided by 30, in the middle
 * range the remainder over 0x258000 is divided by 0x12C
 * with the 0x20 marker bit (and bit 6 when the value
 * exceeds 0x258000), and above 0x4AFED4 the first byte is
 * zeroed and the value returned unchanged. a2/a3 are
 * unused and stay neutral (2 neutral parameters).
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
uint32_t fn_08361094(uint32_t value, uint32_t out, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    volatile uint8_t *o = (volatile uint8_t *)(uintptr_t)out;
    if (value > 0x4AFED4u) {
        o[0] = 0;
        o[1] = (uint8_t)(o[1] & ~0x1Fu);
        return value;
    }
    uint32_t v;
    if (value > 0x3BFC3u) {
        uint32_t rem = value - 0x258000u * (value / 0x258000u);
        uint32_t q = rem / 0x12Cu;
        o[0] = (uint8_t)q;
        v = ((q >> 8) & 0x1Fu) | 0x20u;
        if (value > 0x258000u)
            v |= 0x40u;
    } else {
        uint32_t q = value / 30u;
        o[0] = (uint8_t)q;
        v = (q >> 8) & 0x1Fu;
    }
    uint32_t merged = v | (o[1] & ~0x7Fu);
    o[1] = (uint8_t)merged;
    return merged;
}
