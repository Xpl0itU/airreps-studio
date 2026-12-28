/*
 * app_fn_082EDCAA -- S865 stock function at 0x082edcaa.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The variable-count shifts keep the render's
 * sh_lsl/sh_asr helpers: their count semantics are
 * observable.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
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
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
uint32_t ext_082eb394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082edcaa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t x = ext_082eb394(a1, a1, a2, a3);
    uint32_t y = ext_082eb394(a0, a1, a2, a3);
    uint32_t s1 = a1 << ((0x0Fu - x) & 0xFFu);
    uint32_t s2 = sh_lsl(a0, 0x0Fu - y);
    int32_t sx = (int32_t)(s2 << 16) >> 16;
    uint32_t t2 = (uint32_t)((int32_t)(int16_t)(s2 & 0xFFFFu)
                             * (int32_t)(int16_t)0xF5DB + 0x4000);
    int32_t sy = (int32_t)(s1 << 16) >> 16;
    uint32_t t1 = (uint32_t)((int32_t)(int16_t)(s1 & 0xFFFFu)
                             * (int32_t)(int16_t)0xF5DB + 0x4000);
    uint32_t u2 = (0x1EFCu + sh_asr(t2, 15u)) & 0xFFFFu;
    uint32_t u1 = (0x1EFCu + sh_asr(t1, 15u)) & 0xFFFFu;
    uint32_t p2 = (uint32_t)(sx * (int32_t)u2);
    uint32_t p1 = (uint32_t)(sy * (int32_t)u1);
    uint32_t d = y - x;
    uint32_t left = (d << 0x0Bu) + sh_asr(p2 + 0x4000u, 15u);
    return left - sh_asr(p1 + 0x4000u, 15u);
}
