/*
 * app_fn_081EAEA8 -- S865 stock function at 0x081eaea8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The loop body runs four
 * times (the render's counter reaches zero on the fifth
 * head); the return value is the last body call's result,
 * as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081eaea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint32_t ret = ext_08309260(0x08338DD8u, 0x0601F30Bu, 0u, a3);
    uint32_t p = 0x1423095Cu;
    for (uint32_t n = 5;;) {
        n = (n - 1u) & 0xFFu;
        if (n == 0)
            break;
        ext_082665c0(p, 0u, 0x1Cu, a3);
        ret = ext_082665c0(p + 8u, 0u, 6u, a3);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 4) = 0xFFFFu;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 16) = 0u;
        p += 0x1Cu;
    }
    return ret;
}
