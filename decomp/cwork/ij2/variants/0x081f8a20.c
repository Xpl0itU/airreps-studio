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

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f8a20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t key = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4)
        - 0x1E00u;
    uint32_t d = key - 7u;
    if (d > 8u) return 0;
    if (d == 0) {
        ext_08267e20(0x06026210u + 0x46u, 0x06026210u, 0x233u, d);
        return 0;
    }
    return a0;
}
