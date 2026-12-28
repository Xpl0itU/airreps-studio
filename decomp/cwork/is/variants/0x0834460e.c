/*
 * ring_buffer_advance_count__0834460e -- S865 stock function at 0x0834460e.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The count is the render's IT
 * arm on the flags of (0 - (x + 1)): when that difference
 * is not negative the count is the negated low bits, then
 * masked to a byte, exactly as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ring_buffer_advance_count__0834460e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 == 0)
        return 0xFFFFFFFFu;
    uint32_t x = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t y = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    if (y == x)
        return ~2u;
    uint32_t t = x + 1u;
    uint32_t neg = 0u - t;
    uint32_t cnt = t & 0x1Fu;
    if ((int32_t)neg >= 0)
        cnt = 0u - (neg & 0x1Fu);
    cnt &= 0xFFu;
    if (a1 != 0) {
        uint32_t idx = a0 + (x << 2);
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)idx
                                            + 4);
        *(volatile uint32_t *)(uintptr_t)a1 = w;
    }
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)cnt;
    return cnt;
}
