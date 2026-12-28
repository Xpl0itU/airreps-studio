/*
 * app_fn_08258BC0 -- S865 stock function at 0x08258bc0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 992 is passed to
 * ext_08255668. It builds the descriptor (a1, a2, the
 * entry byte at +1004, zeros at +1005/+1007, the pair
 * again at +1008/+1012), runs ext_08255668, and returns
 * the top bit of the leading-zero count of its result,
 * logging it through ext_08309260.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08258bc0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg1;
    *(uint32_t *)(_frame + 996) = arg2;
    *(uint8_t *)(_frame + 1007) = 0;
    *(uint16_t *)(_frame + 1005) = 0;
    *(uint8_t *)(_frame + 1004) = (uint8_t)arg0;
    *(uint32_t *)(_frame + 1008) = arg1;
    *(uint32_t *)(_frame + 1012) = arg2;

    uint32_t v = ext_08255668(1, 0x66u,
                              (uint32_t)(uintptr_t)(_frame + 992) + 0xCu,
                              0xCu);
    uint32_t lz = v ? (uint32_t)__builtin_clz(v) : 32u;
    uint32_t bit = lz >> 5;
    ext_08309260(0x08339008u, 0x060B4A11u, 1, bit);
    return bit;
}
