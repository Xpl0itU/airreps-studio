/*
 * app_fn_0821FD24 -- S865 stock function at 0x0821fd24.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The indirect calls go through the
 * render's own cast form; their results land in the
 * return register, so the return value tracks them (the
 * log call's result when no indirect call runs).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821fd24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint32_t ret = ext_08309260(0x08338C88u, 0x06082FE4u, 0u, a3);
    uint32_t m = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14234754u + 60)
        & 0x00000006u;
    *(volatile uint8_t *)(uintptr_t)0x14234754u = (uint8_t)2u;
    if (m != 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14234754u + 60) =
            (uint8_t)4u;
        return ret;
    }
    uint32_t p = 0x14234754u + 0x00000014u;
    for (uint32_t i = 0;; i++) {
        if (i == 0x0000000Au)
            return ret;
        uint32_t fn = *(volatile uint32_t *)(uintptr_t)p;
        p += 4;
        if (fn != 0)
            ret = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
                   (uintptr_t)fn)(0x00000003u, 0u, 0u, 0u);
    }
}
