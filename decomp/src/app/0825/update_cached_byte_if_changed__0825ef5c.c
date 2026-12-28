/*
 * update_cached_byte_if_changed__0825ef5c -- S865 stock function at 0x0825ef5c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slot is dead, so no
 * frame is retained. The byte comparison is a full-word
 * compare against the entry a0, as the render computes
 * it; the store writes a0's low byte. The return value is
 * the first callee's result on every path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t update_cached_byte_if_changed__0825ef5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t res = ext_08309260(0x08339008u, 0x060BAB37u, 0x00000001u, a0);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x1423B3A0u;
    if (p != 0) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12);
        if (b != a0)
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12) = (uint8_t)a0;
    }
    return res;
}
