/*
 * app_fn_082EDC68 -- S865 stock function at 0x082edc68.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A pure fixed-point polynomial
 * on the entry value (square plus 0x1000, two
 * (int16 x int16 + 0x4000) >> 15 refinement rounds with
 * constants 0xFD8E / 0x2055 / 0x1DE0), returning the
 * 16-bit sign-extended result against 0x8000 minus the
 * input >> 13. No memory is touched and no call is made.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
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
uint32_t fn_082edc68(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t t = arg0 * arg0 + 0x1000u;
    int32_t s = (int32_t)(t << 3) >> 16;
    int32_t q = (int32_t)t >> 13;
    int32_t u = (int32_t)(int16_t)s * (int32_t)(int16_t)0xFD8E +
                (int32_t)0x4000;
    uint32_t w = (uint32_t)(0x2055 + (u >> 15)) & 0xFFFFu;
    int32_t x = (int32_t)((uint32_t)s * w + 0x4000u);
    int32_t y = (x >> 15) - 0x1DE0;
    int32_t z = (int32_t)(int16_t)s * (int32_t)(int16_t)y +
                (int32_t)0x4000;
    uint32_t out = (uint32_t)(0x8000 - q) + (uint32_t)(z >> 15);
    return (uint32_t)((int32_t)(out << 16) >> 16);
}
