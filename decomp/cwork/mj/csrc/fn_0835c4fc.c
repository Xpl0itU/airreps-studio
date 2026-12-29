/*
 * app_fn_0835C4FC -- S865 stock function at 0x0835c4fc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the third
 * callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835c0bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083667e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835c4fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0834baf4(0x00000013u, a1, a2, a3);
    uint32_t v = ext_083667e8(0x0429025Cu, a1, a2, a3);
    uint32_t w = ext_0835c0bc(v, a1, a2, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0402445Cu + 28) =
        0x0000001Fu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0402445Cu + 20) =
        0x040196B5u;
    *(volatile uint32_t *)(uintptr_t)0xB0010700u = 0x01000000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0010700u + 4) =
        0x01000000u;
    return w;
}
