/*
 * app_fn_081D11EC -- S865 stock function at 0x081d11ec.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's shift helpers are kept verbatim: their
 * shift-count semantics (count & 0xFF, result 0 from 32)
 * are observable and plain C shifts do not reproduce them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d10bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d117c(uint32_t, uint32_t, uint32_t, uint32_t);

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

uint32_t fn_081d11ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    *(uint32_t *)(fbuf + 0) = a0;
    *(uint32_t *)(fbuf + 4) = a1;
    ext_081d117c(a0, a1, a2, a3);
    fbuf[5] = (uint8_t)a0;
    fbuf[4] = (uint8_t)((a0 >> 8) & 0xFu);
    uint32_t base = (uint32_t)(uintptr_t)fbuf;
    ext_081d10bc(base + 4u, base, 2u, a3);
    uint32_t v = (uint32_t)fbuf[0] + sh_lsl((uint32_t)fbuf[1], 8u);
    return sh_lsr(v, a2) & a1;
}
