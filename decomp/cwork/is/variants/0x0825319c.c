/*
 * update_cached_byte_and_key__0825319c -- S865 stock function at 0x0825319c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's one frame store
 * is a dead save (no frame pointer escapes), so the frame
 * is dropped. Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825315c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825317c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t update_cached_byte_and_key__0825319c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t G = 0x1423B00Cu;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4);
    uint32_t t = ext_08309260(0x08339008u, 0x060AE07Fu, 2u, b);
    b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4);
    if (b != a0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4) = (uint8_t)a0;
        ext_0825315c(t, 0x060AE07Fu, 2u, b);
        uint32_t u = ext_081e640c(0xF324u, G, 8u, b);
        if (a1 != 0)
            ext_0825317c(u, G, 8u, b);
    }
    return 0;
}
