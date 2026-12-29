/*
 * app_fn_081CCF70 -- S865 stock function at 0x081ccf70.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The variable-count shift keeps the render's sh_lsl
 * helper: its count semantics are observable.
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
    _shc = 0; return 0; }
uint32_t ext_081cd37e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd39c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ccebc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e10c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ccf70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v1 = ext_081cd37e(a0, a1, a2, a3);
    uint32_t v2 = ext_081ccebc(a0, a1, a2, a3);
    if (v2 == 0) return ~1u;
    if (v1 > 3u) return ~1u;
    uint32_t e = 0x040244E8u + (v1 << 4);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)e;
    if (b == 1u) return ~2u;
    ext_082665c0(e, 0u, 0x10u, b);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 12) = 0u;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(0xA2130C00u + 4u);
    uint32_t nw = sh_lsl(1u, a0) | w;
    *(volatile uint32_t *)(uintptr_t)(0xA2130C00u + 4u) = nw;
    ext_081cd39c(a0, w, 0xA2130C00u, nw);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(0x14209468u + a0);
    ext_081e10c8(b2, w, 0xA2130C00u, nw);
    return 0;
}
