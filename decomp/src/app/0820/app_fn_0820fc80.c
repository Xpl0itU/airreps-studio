/*
 * app_fn_0820FC80 -- S865 stock function at 0x0820fc80.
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

uint32_t ext_0820fc38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820fc80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t v = ext_0820fc38(a0, a1, a2, a3);
    if (v == 0)
        ext_08267e20(0x06074154u + 0x51u, 0x06074154u, 0x21Cu, a3);
    uint32_t b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 9);
    uint32_t ret = ext_08309260(0x08339484u, 0x060741A9u, 1u, b9);
    uint32_t b14 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 14);
    if (b14 & 2u) return ret;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 14) = (uint8_t)(b14 | 2u);
    uint32_t t = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 16);
    /* OC Phase 1 (NX R1 F15): stock ends in bx r3 through
     * the function pointer at v + 16 with (4, v, entry a1,
     * the pointer itself in the r3 slot); restore the
     * indirect call and return its result. */
    uint32_t (*fp)(uint32_t, uint32_t, uint32_t, uint32_t) =
        (uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)t;
    return fp(4u, v, a1, t);
}
