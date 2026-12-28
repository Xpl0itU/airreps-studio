/*
 * app_fn_08218A54 -- S865 stock function at 0x08218a54.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Bit 1 of the word at rec+16
 * gates a flag set at rec+12 (bit 14) plus an
 * ext_08218a14 call; bit 0 of the same word gates an
 * ext_082267e4 call on the sign-extended low byte of a1,
 * whose zero result clears bit 0. The render's epilogue
 * loads the ext_08309260 argument triple and returns its
 * first argument 0x08339484 unconditionally -- the call
 * itself is not in the render and is not invented here.
 * The entry a3 is overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08218a14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082267e4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08218a54(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(rec + 16);
    if ((int32_t)(w << 30) < 0) {
        uint32_t v = *(volatile uint32_t *)(uintptr_t)(rec + 12) | 0x4000u;
        *(volatile uint32_t *)(uintptr_t)(rec + 12) = v;
        ext_08218a14(rec, arg1, arg2, v);
    }
    uint32_t bit = *(volatile uint32_t *)(uintptr_t)(rec + 16) & 1u;
    if (bit != 0) {
        if (ext_082267e4((uint32_t)((int32_t)(arg1 << 24) >> 24), arg1, arg2, bit) == 0)
            *(volatile uint32_t *)(uintptr_t)(rec + 16) &= ~1u;
    }
    return 0x08339484u;
}
