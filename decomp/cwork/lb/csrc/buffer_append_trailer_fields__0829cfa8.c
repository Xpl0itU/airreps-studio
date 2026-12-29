/*
 * buffer_append_trailer_fields__0829cfa8 -- S865 stock function at 0x0829cfa8.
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

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t buffer_append_trailer_fields__0829cfa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t p = ext_0829b5b2(0xFFu, 3u, 8u, a3);
    if (p == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)p;
    uint32_t end = p + len;
    ext_0829b5ce(0xFFu, 3u, p, a3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + len) = 0x13u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1) = (uint8_t)a1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)end + 4) = a0;
    ext_082d11a0(p, 0u, p, 0x13u);
    return 1;
}
