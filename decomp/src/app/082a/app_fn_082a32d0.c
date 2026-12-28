/*
 * app_fn_082A32D0 -- S865 stock function at 0x082a32d0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The second bit test's shift
 * count is the render's IT arm on the flags of (0 - t2):
 * when that difference is not negative the count is the
 * negated low bits, which can be huge, so the shift goes
 * through the lsl32 helper spelling out the render's
 * sh_lsl semantics. The sign-extension steps are the
 * render's own.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

static inline __attribute__((always_inline)) uint32_t
lsl32(uint32_t v, uint32_t n)
{
    n &= 0xFFu;
    if (n == 0) return v;
    if (n < 32) return v << n;
    return 0;
}

uint32_t fn_082a32d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t G = 0x142422A4u;
    uint32_t t = a1 << 1;
    uint32_t idx = G + (a1 >> 2);
    uint32_t mask = 1u << ((t & 6u) & 0xFFu);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)idx + 112);
    uint32_t acc = (uint32_t)((int32_t)((b & mask) << 24) >> 24);
    if (a1 != 0x27u) {
        uint32_t t2 = t + 1u;
        uint32_t neg = 0u - t2;
        uint32_t idx2 = G + (t2 >> 3);
        uint32_t cnt = t2 & 7u;
        if ((int32_t)neg >= 0)
            cnt = 0u - (neg & 7u);
        uint32_t mask2 = lsl32(1u, cnt);
        uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)idx2
                                            + 112);
        acc = (uint32_t)((int32_t)((acc | (b2 & mask2)) << 24) >> 24);
    }
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)(acc != 0 ? 0u : 0x14u);
    return a0;
}
