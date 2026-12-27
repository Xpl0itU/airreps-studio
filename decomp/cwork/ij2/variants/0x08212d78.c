/*
 * app_fn_08212D78 -- S865 stock function at 0x08212d78.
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

uint32_t ext_08212cd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08212d78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    ext_08309260(0x08339484u, 0x06075F36u, 1u, a0);
    if (a0 > 100u) return 0x03FFFFF1u;
    uint32_t q = a0 / 10u;
    if (q >= 9u) q = 9u;
    const uint32_t base = 0x14232D58u;
    uint32_t end = base + 0x2B0u;
    for (uint32_t p = base; p != end; p += 0xACu) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 17)
            & 2u;
        uint32_t arg1 = (b != 0) ? a0 : q;
        uint32_t arg2 = (b != 0) ? 1u : 0u;
        ext_08212cd4(p, arg1, arg2, a3);
    }
    return 0;
}
