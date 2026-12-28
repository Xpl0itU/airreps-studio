/*
 * find_first_active_record__08206cd0 -- S865 stock function at 0x08206cd0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The scan continues while
 * (int32)(word - 1) <= 0, the render's signed flags test
 * on word - 1; the found index is the pre-increment value,
 * as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t find_first_active_record__08206cd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t base = 0x142325D0u;
    uint32_t p = base;
    uint32_t found = 0;
    int hit = 0;
    for (uint32_t i = 0; i < 4; i++) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 16);
        found = i;
        p += 0x4Cu;
        if ((int32_t)(w - 1u) > 0) {
            hit = 1;
            break;
        }
    }
    if (!hit)
        return 0;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base
                                        + found * 0x4Cu);
    ext_08309260(0x08338CC0u, 0x06068271u, 1u, h);
    *(volatile uint8_t *)(uintptr_t)0x14232700u = 1u;
    return 0x03FFFFF9u;
}
