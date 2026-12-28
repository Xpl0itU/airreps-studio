/*
 * app_fn_081F2210 -- S865 stock function at 0x081f2210.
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

uint32_t ext_081f4214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822600c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f2210(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t v = ext_081f4214(0x5Bu, 0x0E12u, 1u, a1);
    if (v == 0) return v;
    if (a0 != 0) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
        if (b == 1u) {
            uint32_t t = ext_0822600c(b, b, 3u, b);
            if (t != 0) ext_08309e10(0x083393DCu, 0x06023723u, 0u, b);
        }
    }
    *(volatile uint8_t *)(uintptr_t)v = 0u;
    return v;
}
