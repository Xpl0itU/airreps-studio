/*
 * app_find_first_set_bit_five_bytes__08364062 -- S865 stock function at 0x08364062.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The scan returns the index of the
 * first set bit across five bytes (bit index plus byte
 * index times eight, kept to a byte), or 0xFF when none
 * is set; the render's shift form is the plain shift for
 * the non-negative byte values involved.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t find_first_set_bit_five_bytes__08364062(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t ptr = a0;
    for (uint32_t i = 0;; i = (i + 1) & 0xFFu) {
        if (i == 5)
            return 0x000000FFu;
        uint32_t c = *(volatile uint8_t *)(uintptr_t)ptr;
        for (uint32_t bit = 0; bit != 8; bit++) {
            if (((c >> bit) & 0x00000001u) != 0)
                return (bit + (i << 3)) & 0xFFu;
        }
        ptr++;
    }
}
