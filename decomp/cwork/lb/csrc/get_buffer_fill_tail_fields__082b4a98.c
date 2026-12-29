/*
 * get_buffer_fill_tail_fields__082b4a98 -- S865 stock function at 0x082b4a98.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The null-lookup path returns 0; the
 * working path returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abf16(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af3ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t get_buffer_fill_tail_fields__082b4a98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_082abf16(0x00000006u, 0x0000000Cu, a2, a3);
    if (v == 0)
        return 0;
    uint32_t e = v + 2 + *(volatile uint16_t *)(uintptr_t)v;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 1) = (uint8_t)a1;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)e + 2) =
        *(volatile uint16_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 424);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 4) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 273);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 274);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)e + 5) = (uint8_t)b;
    ext_082af3ec(v, a0, b, e);
    return 1;
}
