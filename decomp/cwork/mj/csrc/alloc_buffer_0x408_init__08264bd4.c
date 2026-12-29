/*
 * alloc_buffer_0x408_init__08264bd4 -- S865 stock function at 0x08264bd4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t alloc_buffer_0x408_init__08264bd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    uint32_t p = ext_083096b0(0x408u, a1, a2, a3);
    if (p == 0)
        return 0xFFFFFFFFu;
    ext_082665c0(p, 0u, 0x408u, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 1028) = 0x80u;
    uint32_t h = ext_081cb184(p, 0u, 0x408u, 0x80u);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 1024) = (uint16_t)h;
    ext_0822b1f4(p, 0u, 0x408u, 0x80u);
    ext_08309090(p, 0u, 0x408u, 0x80u);
    return 0;
}
