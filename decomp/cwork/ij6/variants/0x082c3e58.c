/*
 * app_fn_082C3E58 -- S865 stock function at 0x082c3e58.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It looks the record's first
 * byte up through ext_082d0ab0 and submits the +12 word
 * through ext_08308dc0; when the node exists, its +552
 * byte is set, the +88 word shifted left 4 is
 * non-negative and the result shifted left 4 is negative,
 * it increments the word at the +12 pointer + 64 and
 * stores the result at +88. Returns the ext_08308dc0
 * result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308dc0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082c3e58(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t node = ext_082d0ab0(*(volatile uint8_t *)(uintptr_t)rec,
                                 arg1, arg2, arg3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(rec + 12);
    uint32_t v = ext_08308dc0(w, arg1, arg2, arg3);
    if (node == 0)
        return v;
    if (*(volatile uint8_t *)(uintptr_t)(node + 552) == 0)
        return v;
    uint32_t x = *(volatile uint32_t *)(uintptr_t)(rec + 88);
    if ((int32_t)(x << 4) >= 0)
        return v;
    if ((int32_t)(v << 4) < 0)
        return v;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)(rec + 12);
    *(volatile uint32_t *)(uintptr_t)(p + 64) =
        *(volatile uint32_t *)(uintptr_t)(p + 64) + 1;
    *(volatile uint32_t *)(uintptr_t)(rec + 88) = v;
    return v;
}
