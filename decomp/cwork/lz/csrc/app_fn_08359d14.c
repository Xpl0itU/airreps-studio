/*
 * app_fn_08359D14 -- S865 stock function at 0x08359d14.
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

uint32_t ext_0835e66c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e938(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08359d14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(0x0402445Cu + 36u);
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)w + 564);
    ext_0835e66c(a0, w + 0x1E8u, 0x14245A68u, 0x0402445Cu);
    uint32_t v = ext_0835e938(p + 0x1Cu, 0x14245A68u, 0x14245A68u, 0x0402445Cu);
    uint32_t clz = v ? (uint32_t)__builtin_clz(v) : 32u;
    return clz >> 5;
}
