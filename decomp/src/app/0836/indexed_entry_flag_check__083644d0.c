/*
 * indexed_entry_flag_check__083644d0 -- S865 stock function at 0x083644d0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The sh_lsl sign tests are
 * bit 2 of the byte at +12 and bit 0 of the entry byte at
 * +6. The entry stride is the render's two multiply-by-5
 * steps (25 bytes). The final IT arm clamps any nonzero
 * byte to 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t indexed_entry_flag_check__083644d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b12 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 12);
    if ((b12 & 4u) == 0)
        return 1;
    uint32_t h12 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 12);
    uint32_t idx = (h12 >> 4) & 0x3Fu;
    uint32_t base = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x04026C30u
                                           + 0x1A48u);
    uint32_t entry = idx * 25u + base;
    uint32_t f6 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)entry + 6);
    if ((f6 & 1u) != 0)
        return 1;
    uint32_t v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)entry + 23);
    return (v != 0) ? 1u : v;
}
