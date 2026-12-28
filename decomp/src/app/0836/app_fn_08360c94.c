/*
 * app_fn_08360C94 -- S865 stock function at 0x08360c94.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block.
 * The frame is retained for the two words at frame + 1000
 * and frame + 1004 (the first is passed to the callee and
 * conditionally rewritten). The three range arms and the
 * two tail arms are transcribed with their exact
 * argument registers; the render's division zero guards
 * are vacuous (constant nonzero divisors) and the
 * divisions are written plainly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08360c94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = a1;
    *(uint32_t *)(_frame + 1008) = a2;
    uint32_t w64 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 64);
    *(volatile uint16_t *)(_frame + 1004) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 68);
    *(volatile uint32_t *)(_frame + 1000) = w64;
    uint32_t p32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    uint32_t h10 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p32 + 10);
    uint32_t diff = *(volatile uint32_t *)(uintptr_t)a1 - w64;
    uint32_t v2, v3;
    if ((int32_t)(diff << 4) >= 0) {
        uint32_t nb = h10 + 0x00000001u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 16) = (uint16_t)nb;
        uint32_t h54 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 54);
        v3 = (w64 + (h54 << 2)) & ~0xF0000000u;
        *(volatile uint32_t *)(_frame + 1000) = v3;
        v2 = h54;
    } else {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 16) = (uint16_t)h10;
        v2 = h10;
        v3 = w64;
    }
    uint32_t e = ext_0835e764(a1, (uint32_t)(uintptr_t)(_frame + 1000), v2, v3);
    if (e > 0x0003BFC3u) {
        if (e > 0x004AFED4u) {
            *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0u;
            uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1)
                & ~0x0000001Fu;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)b;
        } else {
            uint32_t rem = e - 0x00258000u * (e / 0x00258000u);
            uint32_t q8 = rem / 0x0000012Cu;
            *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)q8;
            uint32_t byte1 = (((q8 >> 8) & 0x0000001Fu) | 0x00000020u)
                | (((e > 0x00258000u) ? 1u : 0u) << 6);
            uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1)
                & ~0x0000007Fu;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) =
                (uint8_t)(byte1 | b);
        }
    } else {
        uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1)
            & 0x000000C0u;
        uint32_t q = e / 0x0000001Eu;
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)q;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) =
            (uint8_t)(((q >> 8) & 0x0000001Fu) | b1);
    }
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 54);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 9) =
        *(volatile uint32_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 13) = *(volatile uint8_t *)
        ((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32) + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 14) = *(volatile uint8_t *)
        ((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32) + 5);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 15) = *(volatile uint8_t *)
        ((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32) + 6);
    uint32_t mode = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 40);
    uint32_t res;
    if (mode == 2) {
        uint32_t d = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 16)
            - *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 46);
        uint32_t dsh = d << 0x10u;
        if ((int32_t)dsh >= 0) {
            res = ext_08342ba0(a0 + 0x00000004u, a2 + 0x00000029u,
                               0x00000005u, dsh);
        } else {
            res = ext_08342ba0(a0 + 0x00000004u,
                *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32)
                    + 0x0000000Cu,
                0x00000005u, dsh);
        }
    } else {
        res = ext_08342ba0(a0 + 0x00000004u,
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32) + 0x0000000Cu,
            0x00000005u, mode);
    }
    uint32_t b8 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint8_t)
        ((b8 & ~0x000000E0u) | ((0x00000001u << 5) & 0x000000E0u));
    return res;
}
