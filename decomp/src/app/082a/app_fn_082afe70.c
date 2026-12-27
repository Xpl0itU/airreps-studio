/*
 * app_fn_082AFE70 -- S865 stock function at 0x082AFE70.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The loop walks the word
 * range [a0, a0 + (a1 >> 2) * 4), shifting each word left
 * by a2 and OR-ing in the previous word's overflow; the
 * tail block then merges the final partial word. Shift
 * amounts keep the render's & 0xFF masks verbatim. Proof
 * is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082afe70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t count = a1 >> 2;
    uint32_t end = a0 + (count << 2);
    uint32_t carry = 0;
    uint32_t used = 0;
    uint32_t cur = a0;
    while (cur != end) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)cur;
        *(volatile uint32_t *)(uintptr_t)cur = (uint32_t)((w << (a2 & 0xFFu)) | carry);
        used = carry;
        carry = w >> ((0x20u - a2) & 0xFFu);
        cur += 4u;
    }
    uint32_t rem = a1 & 3u;
    if (rem != 0) {
        uint32_t m = 1u << ((rem << 3) & 0xFFu);
        int32_t idx = (int32_t)(count << 16) >> 16;
        uint32_t addr = a0 + ((uint32_t)idx << 2);
        uint32_t w = *(volatile uint32_t *)(uintptr_t)addr;
        uint32_t lo = m - 1u;
        *(volatile uint32_t *)(uintptr_t)addr =
            (uint32_t)(((w << (a2 & 0xFFu)) & lo) | ((0u - m) & w)
                       | (used & lo));
    }
    return a0;
}
