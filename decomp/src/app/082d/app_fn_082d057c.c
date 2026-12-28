/*
 * app_fn_082D057C -- S865 stock function at 0x082d057c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The variable-count shift uses the render's own
 * sh_lsl helper, kept verbatim.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1650(uint32_t, uint32_t, uint32_t, uint32_t);
static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
uint32_t fn_082d057c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t byte = *(volatile uint8_t *)(
        (uint8_t *)(uintptr_t)*(volatile uint32_t *)(
            (uint8_t *)(uintptr_t)a0 + 16) + 4);
    if (byte != 5u) return 0;
    uint32_t idx = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    ext_082d1650(*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8),
                 a1, a2, byte);
    uint32_t mask = sh_lsl(1u, idx);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x14242404u + 8u);
    uint32_t nb = b & ~mask;
    *(volatile uint8_t *)(uintptr_t)(0x14242404u + 8u) = (uint8_t)nb;
    ext_082665c0(a0, 0u, 0x28u, nb);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = 0xFFu;
    return 1;
}
