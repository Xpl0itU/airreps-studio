/*
 * app_fn_082E651C -- S865 stock function at 0x082e651c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained: the
 * +992..+1004 slots form the argument block whose +1000
 * address is passed to ext_0830a3a0 / ext_081fd1b6 /
 * ext_083091c0. It submits through ext_08309df0, spins
 * while the word at 0xB000011C has bit 0 set, resolves
 * through ext_082d0d34 (0 on failure) and ext_082d5578,
 * copies the resolved node's +12 pointer's +76 word and
 * +72 halfword into the frame block when present, runs
 * ext_0830a250, submits the frame block through
 * ext_0830a3a0, stores the ext_081fd1b6 result at a2,
 * runs ext_083091c0, halves the +4 halfword of a1 and
 * returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd1b6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309df0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a3a0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e651c(uint32_t arg0, uint32_t obj, uint32_t out, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = obj;
    *(uint32_t *)(_frame + 1000) = out;
    *(uint32_t *)(_frame + 1004) = arg3;
    *(uint32_t *)(_frame + 996) = arg0;

    ext_08309df0(arg0, obj, out, arg3);
    uint32_t base = *(uint32_t *)(_frame + 996);
    while ((*(volatile uint32_t *)(uintptr_t)(0xB0000000u + 284) & 1u) != 0) {
    }
    uint32_t v = ext_082d0d34(base, obj, out, 0xB0000000u);
    if (v == 0)
        return 0;
    uint32_t v2 = ext_082d5578(v, obj, out, 0xB0000000u);
    *(uint32_t *)(_frame + 1000) = 0;
    *(uint32_t *)(_frame + 1004) = 0;
    uint32_t c2 = out, c3 = 0xB0000000u;
    if (v2 != 0) {
        uint32_t p = *(volatile uint32_t *)(uintptr_t)(v2 + 12);
        c3 = p;
        if (p != 0) {
            c2 = *(volatile uint32_t *)(uintptr_t)(p + 76);
            c3 = *(volatile uint16_t *)(uintptr_t)(p + 72);
            *(uint32_t *)(_frame + 1000) = c2;
            *(uint16_t *)(_frame + 1004) = (uint16_t)c3;
        }
    }
    uint32_t v3 = ext_0830a250(v2, obj, c2, c3);
    uint32_t v4 = ext_0830a3a0(obj, (uint32_t)(uintptr_t)(_frame + 992) + 8u,
                               0, c3);
    uint32_t v5 = ext_081fd1b6(v4, (uint32_t)(uintptr_t)(_frame + 992) + 8u,
                               0, c3);
    *(volatile uint32_t *)(uintptr_t)out = v5;
    ext_083091c0(v3, (uint32_t)(uintptr_t)(_frame + 992) + 8u, 0, c3);
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(obj + 4);
    *(volatile uint16_t *)(uintptr_t)(obj + 4) = (uint16_t)(hw >> 1);
    return 1;
}
