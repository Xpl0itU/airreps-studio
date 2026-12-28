/*
 * copy_strided_word_pairs__082e8c66 -- S865 stock function at 0x082e8c66.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The count is the third argument
 * halved with the render's sign-corrected shift (signed
 * division by two, rounding toward zero); each step
 * copies one word pair between the two strided streams.
 * The return value is the first argument, unchanged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t copy_strided_word_pairs__082e8c66(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t t = a2 + (a2 >> 31);
    int32_t n = (int32_t)t >> 1;
    for (int32_t i = 0; i < n; i++) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + (i << 3)) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + (i << 3));
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)(a0 + 4) + (i << 3)) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)(a1 + 4) + (i << 3));
    }
    return a0;
}
