/*
 * app_fn_081D0840 -- S865 stock function at 0x081d0840.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. The seed is capped
 * at 0xC350 (the cap flag word at 0xA21E0000 + 52 records
 * whether the cap engaged), then a short mixing loop runs
 * at most eight rounds of divide-and-compare against 0x40;
 * the final counter and quotient bytes land at
 * 0xA21E0000 + 49 and + 48, and seed << 1 is returned.
 * a0, a2 and a3 are unused and stay neutral (3 neutral
 * parameters).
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
uint32_t fn_081d0840(uint32_t a0, uint32_t seed, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a2; (void)a3;
    uint32_t capped = (seed <= 0xC350u) ? 1u : 0xC350u;
    *(volatile uint32_t *)(0xA21E0000u + 52) = 0;
    if (seed <= 0xC350u)
        *(volatile uint32_t *)(0xA21E0000u + 52) = capped;
    uint32_t state = 0x018CBA7Fu + (seed << 1);
    uint32_t step = seed << 1;
    uint32_t count = 1;
    uint32_t quot = 0;
    while (count != 9) {
        uint32_t sum = state + 0xFE734581u;
        quot = sum ? (state / sum) : 0;
        quot &= 0xFFu;
        state += step;
        if (quot <= 0x40u)
            break;
        count = (count + 1) & 0xFFu;
    }
    *(volatile uint8_t *)(0xA21E0000u + 49) = (uint8_t)((count - 1) & 0xFFu);
    *(volatile uint8_t *)(0xA21E0000u + 48) = (uint8_t)((quot - 1) & 0xFFu);
    return step;
}
