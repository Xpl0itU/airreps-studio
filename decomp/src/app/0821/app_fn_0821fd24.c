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

uint32_t ext_0821fc88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821fd24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint32_t ret = ext_08309260(0x08338C88u, 0x06082FE4u, 0u, a3);
    /* OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.8): stock's only
     * exit tail-calls the follow-on handler dispatch
     * 0x821fc88 (pop.w, b.w @0x0821fd64) with the
     * register state the path leaves — tracked here
     * exactly as stock leaves it (r1 = the log tag and
     * r3 = a3 until a handler call zeroes r1/r2/r3,
     * r2 = 2 after the state store, 4 on the mode
     * path); the twin returned the walk result and
     * never dispatched. */
    uint32_t r1v = 0x06082FE4u, r2v = 2u, r3v = a3;
    uint32_t m = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14234754u + 60)
        & 0x00000006u;
    *(volatile uint8_t *)(uintptr_t)0x14234754u = (uint8_t)2u;
    if (m != 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14234754u + 60) =
            (uint8_t)4u;
        return ext_0821fc88(ret, r1v, 4u, r3v);
    }
    uint32_t p = 0x14234754u + 0x00000014u;
    for (uint32_t i = 0;; i++) {
        if (i == 0x0000000Au)
            return ext_0821fc88(ret, r1v, r2v, r3v);
        uint32_t fn = *(volatile uint32_t *)(uintptr_t)p;
        p += 4;
        if (fn != 0) {
            r1v = 0u; r2v = 0u; r3v = 0u;
            ret = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
                   (uintptr_t)fn)(0x00000003u, 0u, 0u, 0u);
        }
    }
}
