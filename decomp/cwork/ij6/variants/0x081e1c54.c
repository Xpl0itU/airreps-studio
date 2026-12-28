/*
 * app_fn_081E1C54 -- S865 stock function at 0x081e1c54.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores, as the render performs them. It logs
 * through ext_08309260, rejects a0 above 0x17 (log id
 * 0x06014115) and a1 above 0xE (log id 0x06014145) with a
 * log return, otherwise writes a1 into the 4-bit field
 * (a0 & 7) of the word at *(uint32_t *)0x14206D50 +
 * (a0 >> 3) * 4 + 256, and when the byte at the per-entry
 * record (0x0830C4AF + 0x16 * a0) + 21 is nonzero, stores
 * (1 << that byte) at the address formed by the +20 byte
 * plus 0xA20C0004. Returns the field mask.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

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
uint32_t fn_081e1c54(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;
    *(uint32_t *)(_frame + 1000) = arg1;

    ext_08309260(0x08339318u, 0x060140DEu, 2, arg0);
    if (arg0 > 0x17u)
        return ext_08309260(0x08339318u, 0x06014115u, 0, arg0);
    if (arg1 > 0xEu)
        return ext_08309260(0x08339318u, 0x06014145u, 0, arg0);
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x14206D50u;
    uint32_t slot = base + ((arg0 >> 3) << 2);
    uint32_t shift = (arg0 & 7u) << 2;
    uint32_t mask = 0xFu << shift;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(slot + 256);
    *(volatile uint32_t *)(uintptr_t)(slot + 256) =
        (arg1 << shift) | (w & ~mask);
    uint32_t p = 0x0830C4AFu + 0x16u * arg0;
    uint32_t b21 = *(volatile uint8_t *)(uintptr_t)(p + 21);
    if (b21 != 0) {
        uint32_t bit = (b21 >= 32u) ? 0u : (1u << b21);
        uint32_t addr = *(volatile uint8_t *)(uintptr_t)(p + 20) + 0xA20C0004u;
        *(volatile uint32_t *)(uintptr_t)addr = bit;
    }
    return mask;
}
