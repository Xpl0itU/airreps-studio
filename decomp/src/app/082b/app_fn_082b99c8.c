/*
 * app_fn_082B99C8 -- S865 stock function at 0x082b99c8.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The two (0 - d) + d + carry sequences are the
 * render's equality idiom: each yields 1 exactly
 * when the difference is zero.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b99c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    ext_082cf634(*(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4),
                 0u, 5u, a0);
    uint32_t base7 = a1 + *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 135);
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
    int32_t s8 = (int32_t)*(volatile int8_t *)(
        (uint8_t *)(uintptr_t)base7 + 120);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + h) = 0x24u;
    uint32_t out = a0 + h;
    uint32_t t = ext_082d2fec(0x18u, a1 + 0x1D4u, 0x24u, h);
    uint32_t byte4;
    if (t != 0) {
        byte4 = 0xFFu;
    } else {
        int32_t c122 = (int32_t)*(volatile int8_t *)(
            (uint8_t *)(uintptr_t)0x14242404u + 122);
        uint32_t b428 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 428);
        int32_t sub = (int32_t)*(volatile int8_t *)(
            (uint8_t *)(uintptr_t)base7 + 130);
        int32_t adj = (b428 != 0) ? ~0x27 : c122;
        int32_t diff = sub - adj;
        byte4 = (diff <= 0) ? 0u : (uint32_t)diff;
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 4) = (uint8_t)byte4;
    uint32_t cur = *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 4);
    ext_081fd344(0u, 0x060C707Bu, 1u, cur);
    int32_t d1 = (int32_t)*(volatile int8_t *)(
        (uint8_t *)(uintptr_t)base7 + 124) - s8;
    uint32_t bit0 = (d1 == 0) ? 1u : 0u;
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 1)
        = (uint8_t)((b1 & ~1u) | (bit0 & 1u));
    int32_t d2 = (int32_t)*(volatile int8_t *)(
        (uint8_t *)(uintptr_t)base7 + 122) - s8;
    uint32_t bit1 = (d2 == 0) ? 1u : 0u;
    uint32_t b1b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 1)
        = (uint8_t)((b1b & 1u) | (bit1 << 1));
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 2)
        = (uint8_t)(int32_t)*(volatile int8_t *)(
            (uint8_t *)(uintptr_t)a1 + 133);
    int32_t avg = (int32_t)*(volatile int16_t *)(
        (uint8_t *)(uintptr_t)0x142422A4u + 130) / 10;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 3)
        = (uint8_t)(s8 + avg);
    return ext_082d11a0(a0, 2u, 0xAu, (uint32_t)avg);
}
