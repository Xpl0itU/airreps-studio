/*
 * app_fn_0820C2EC -- S865 stock function at 0x0820c2ec.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store is dead, so no
 * frame is retained. The return value is 0 on the early
 * paths and 2 on every worked path, as the render leaves
 * it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082663fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08266460(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820c2ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_08309260(0x08338924u, 0x06070AAAu, 0x00000002u, a0);
    if (a1 == 0)
        return 0;
    if (a0 == 1) {
        if (a3 != 2)
            return 0;
        ext_08266460(a3, a1, a2, a0);
        ext_08309260(0x08338924u, 0x06070AFBu, a0,
                     *(volatile uint16_t *)(uintptr_t)a2);
        return 2;
    }
    if (a0 != 0)
        return 2;
    if (a3 == 0)
        return 2;
    uint32_t v = ext_082663fc(0x00000001u, a1, a2, a3);
    *(volatile uint16_t *)(uintptr_t)a2 = (uint16_t)v;
    ext_08309260(0x08338924u, 0x06070B41u, 0x00000001u, v);
    return 2;
}
