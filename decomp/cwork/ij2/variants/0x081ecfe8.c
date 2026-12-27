/*
 * app_fn_081ECFE8 -- S865 stock function at 0x081ecfe8.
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

uint32_t ext_0823ac40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ecfe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0) return 3u;
    if (a3 != 0) return 2u;
    uint32_t ret = ext_0823ac40(a0, a1, a2, a3);
    if (ret != 0) return 1u;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)a2;
    *(volatile uint32_t *)(uintptr_t)a2 = w - 0x1000u;
    return 0u;
}
