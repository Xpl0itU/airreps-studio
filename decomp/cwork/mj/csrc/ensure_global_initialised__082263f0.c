/*
 * ensure_global_initialised__082263f0 -- S865 stock function at 0x082263f0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e0c2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08226388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309760(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ensure_global_initialised__082263f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x1423520Cu;
    uint32_t cur = g;
    if (g == 0) {
        cur = ext_08309760(1u, a1, a2, g);
        *(volatile uint32_t *)(uintptr_t)0x1423520Cu = cur;
    }
    ext_08226388(cur, a1, a2, a3);
    return ext_081e0c2c(a0, a1, a2, a3);
}
