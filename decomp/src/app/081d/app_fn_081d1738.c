/*
 * app_fn_081D1738 -- S865 stock function at 0x081d1738.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's switch on the entry value only shuffles
 * caller-saved registers (r1/r2) per arm and returns the
 * entry value on every arm; no arm has an observable
 * effect, so the body is the return alone.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1608(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d1738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    /* OC Phase 1 (NX R1 F1): the tbb arms for a0 in
     * {0..6, 11} end in a tail branch to 0x081d1608 with
     * r0 = a0, r1 = 1 and r2 = 1 for a0 == 2, else the
     * entry r2 (= entry a1, saved by the entry mov);
     * arms 7..10 and a0 > 11 return a0. (Byte check of
     * the tbb table at 0x081d1742: entry[10] = 32 lands
     * on the bx lr arm, so a0 = 10 returns, contra the
     * NX prose which grouped 10 with 11.) */
    switch (a0) {
    case 0: case 1: case 3: case 4: case 5: case 6: case 11:
        return ext_081d1608(a0, 1u, a1, a3);
    case 2:
        return ext_081d1608(a0, 1u, 1u, a3);
    default:
        return a0;
    }
}
