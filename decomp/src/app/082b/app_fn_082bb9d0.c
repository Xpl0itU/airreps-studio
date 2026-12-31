/*
 * app_fn_082BB9D0 -- S865 stock function at 0x082bb9d0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The paths that run the third call
 * return the first argument (the render's tail form);
 * the fall-through paths return the second call's
 * result, as the render leaves it in the return register.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bb9ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0e64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb96c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb986(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bb9d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_082bb9ac(a0, a1, a2, a3);
    uint32_t v = ext_082d0e64(a0, 0x00000002u, a2, a3);
    uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
    if (b5 == 1) {
        if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 128) != 1)
            return v;
        ext_082d0e64(a0, 0x00000001u, a2, b5);
        return ext_082bb986(a0, a0, a2, b5);
    }
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 116) != 1)
        return v;
    ext_082d0e64(a0, 0x00000001u, a2, b5);
    return ext_082bb96c(a0, a0, a2, b5);
}
