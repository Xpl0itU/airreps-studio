/*
 * app_alloc_struct_install_handlers__08240064 -- S865 stock function at 0x08240064.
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

uint32_t ext_0823fea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t alloc_struct_install_handlers__08240064(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t v = ext_08308c90(0x50u, a1, a2, a3);
    if (v == 0) return v;
    ext_08309c20(v, 0u, 0x50u, a3);
    ext_0823fea8(v, 0u, 0x50u, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 68) = 0x0823FFF1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 72) = 0x0823FF61u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 76) = 0x0823FF25u;
    return v;
}
