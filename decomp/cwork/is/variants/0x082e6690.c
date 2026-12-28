/*
 * copy_split_for_short_lengths__082e6690 -- S865 stock function at 0x082E6690.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Both arms converge on the
 * final call with their own argument values, as written.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t copy_split_for_short_lengths__082e6690(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t h6 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 6);
    if (h6 - 8u > 1u) {
        ext_081fd344(0u, 0x0605A9FDu, 1u, h6);
        return ext_08309de0(a0, a1, a2, h6);
    }
    uint32_t d = (a2 - 0xCu) & 0xFFFFu;
    ext_081fd344(0u, 0x060D3342u, 2u, d);
    ext_08309de0(a0, a1, 0xCu, d);
    return ext_08309de0(a0 + 0xCu, a1 + 0xCu, d, d);
}
