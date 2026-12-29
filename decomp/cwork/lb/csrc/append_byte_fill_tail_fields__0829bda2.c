/*
 * append_byte_fill_tail_fields__0829bda2 -- S865 stock function at 0x0829bda2.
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

uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb550(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t append_byte_fill_tail_fields__0829bda2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    ext_0829b5ce(b4, 1u, a1, a3);
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + h) = 0x11u;
    uint32_t q = a1 + h;
    uint32_t v = ext_082bb550(a0, 0u, 0x11u, h);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 4) = v;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 8)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 88);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 10)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 90);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 12)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 92);
    return a1;
}
