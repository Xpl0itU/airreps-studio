/*
 * app_fn_08262A18 -- S865 stock function at 0x08262a18.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the mid-function stores, as the render
 * performs them. It logs through ext_08309260, looks the
 * entry value up through ext_0820bba0 (returning 0 on a
 * miss), records the node's +18 and +16 halfwords in the
 * frame, logs again, and returns 0x1420823A when bit 9 of
 * the +16 halfword is set, else 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820bba0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08262a18(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;
    *(uint32_t *)(_frame + 1012) = arg3;
    *(uint32_t *)(_frame + 1012) = arg0;

    ext_08309260(0x08338C18u, 0x060BF267u, 2, arg0);
    uint32_t node = ext_0820bba0(*(uint32_t *)(_frame + 1012),
                                 0x060BF267u, 2,
                                 *(uint32_t *)(_frame + 1012));
    if (node == 0)
        return 0;
    *(uint32_t *)(_frame + 1004) =
        *(volatile uint16_t *)(uintptr_t)(node + 18);
    *(uint32_t *)(_frame + 1000) =
        *(volatile uint16_t *)(uintptr_t)(node + 16);
    ext_08309260(0x08338C18u, 0x060BF2AEu, 3,
                 *(uint32_t *)(_frame + 1012));
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(node + 16);
    if ((int32_t)(hw << 23) < 0)
        return 0x1420823Au;
    return 0;
}
