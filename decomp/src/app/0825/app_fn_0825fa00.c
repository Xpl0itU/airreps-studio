/*
 * app_fn_0825FA00 -- S865 stock function at 0x0825fa00.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The two guard exits return
 * a0, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824b548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825cdb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f71a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825fa00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 != 1)
        return a0;
    if (a1 != 0x40u)
        return a0;
    uint32_t t = ext_0825cdb4(a0, a1, a2, a3);
    if (t == 0)
        return 0;
    const uint32_t G = 0x1423B3DCu;
    ext_08309260(0x08339008u, 0x060BB93Cu, 0u, a3);
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2);
    if (b2 != 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2) = 0u;
        ext_0825f71a(a2, 0x060BB93Cu, 0u, 0u);
    }
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 3);
    if (b3 != 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 3) = 0u;
        ext_0825f71a(7u, 0x060BB93Cu, 0u, 0u);
    }
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4);
    ext_0825f954(b4, 0x060BB93Cu, 0u, 0u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4) = 0u;
    *(volatile uint8_t *)(uintptr_t)G = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 1) = 0u;
    uint32_t v = ext_0824b548(1u, 0x060BB93Cu, 0u, 0u);
    if (v == 0)
        return 0;
    return 1;
}
