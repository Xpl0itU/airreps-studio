/*
 * app_fn_08212E28 -- S865 stock function at 0x08212e28.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame slot
 * round-trips a1 unchanged (no frame pointer escapes), so
 * the frame is dropped. The error return is 0x03FFFFF1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e708(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08212e28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t = ext_08212ec4(a0, a1, a2, a3);
    if (t == 0)
        return 0x03FFFFF1u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)t + 164);
    if (w == 0)
        return 0x03FFFFF1u;
    uint32_t sb = (uint32_t)(int32_t)(*(volatile int8_t *)((uint8_t *)
                                                          (uintptr_t)w
                                                          + 8));
    uint32_t u = ext_0820e708(sb, a0, a1, w);
    ext_08309260(0x08339484u, 0x0607605Au, 1u, u);
    return u;
}
