/*
 * app_fn_081F8A20 -- S865 stock function at 0x081f8a20.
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

uint32_t ext_081f85e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8688(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8778(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f88c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8926(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8978(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f89ba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f89de(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f8a20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t key = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4)
        - 0x1E00u;
    uint32_t d = key - 7u;
    if (d > 8u) return 0;
    if (d == 0) {
        ext_08267e20(0x06026210u + 0x46u, 0x06026210u, 0x233u, d);
        return 0;
    }
    /* OC Phase 1 (NX R1 F14): stock's tbb arms for
     * d = 1..8 tail-branch to the eight handlers with
     * (a0, a2, a2, d) — the entry mov sets r1 = r2;
     * restore the dispatches. */
    switch (d) {
    case 1: return ext_081f85e8(a0, a2, a2, d);
    case 2: return ext_081f8688(a0, a2, a2, d);
    case 3: return ext_081f8778(a0, a2, a2, d);
    case 4: return ext_081f88c0(a0, a2, a2, d);
    case 5: return ext_081f8926(a0, a2, a2, d);
    case 6: return ext_081f8978(a0, a2, a2, d);
    case 7: return ext_081f89ba(a0, a2, a2, d);
    default: return ext_081f89de(a0, a2, a2, d);
    }
}
