/*
 * app_fn_0836173C -- S865 stock function at 0x0836173c.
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

uint32_t fn_0836173c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    if ((b & 6u) == 6u) return 1u;
    if ((b & 0x11u) != 0) {
        if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 224) != 0)
            return 0u;
        if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) > 6u)
            return 1u;
        return (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12) != 0)
               ? 1u : 0u;
    }
    uint32_t p1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 564);
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p1 + 68);
    uint32_t cnt = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p1 + 6);
    /* P1-L5A: stock carries r3 = b & 0x11 into the loop;
     * on this path that mask is 0, so the walk starts at 0. */
    uint32_t i = b & 0x11u;
    uint32_t ret = 1u;
    for (;;) {
        if (cnt <= (i & 0xFFu)) return ret;
        uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur + 1);
        cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)cur + 568);
        if ((b1 & 1u) == 0) ret = 0u;
        i += 1u;
    }
}
