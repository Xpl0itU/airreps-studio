/*
 * app_fn_0833FA28 -- S865 stock function at 0x0833fa28.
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

uint32_t ext_0833f950(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833fa28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x14206DA8u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 20) = 1u;
    uint32_t q = *(volatile uint32_t *)(uintptr_t)0x1422F668u;
    if (q == 0) return a0;
    *(volatile uint32_t *)(uintptr_t)0x1422F668u = 0u;
    uint32_t t = *(volatile uint32_t *)(uintptr_t)0x14206DA0u;
    (void)t;
    return ext_0833f950(0x3E8u, 1u, 1u, 0x14206DA0u);
}
