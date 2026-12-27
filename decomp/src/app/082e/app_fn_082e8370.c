/*
 * app_fn_082E8370 -- S865 stock function at 0x082E8370.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render packs fields from
 * the five bytes at a2 into an accumulator and a signed
 * adjustment value (acc/adj below), with the byte at a2+4
 * steering two of the packing steps through the flags of
 * its own compare (the le1 conditions). Proof is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e7920(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e8370(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0)
        return 0xFFFFFFFFu;
    ext_082665c0(a1, 0u, 0x468u, a3);
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a2;
    *(volatile uint32_t *)(uintptr_t)a0 = 0u;
    uint32_t acc, adj, x1;
    if (b0 > 3u) {
        acc = 0u;
        adj = ~5u;
        x1 = ~1u;
    } else {
        acc = (b0 << 6) & 0xFFu;
        x1 = 0u;
        adj = ~3u;
    }
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 1);
    if (b1 <= 3u) {
        acc |= (b1 << 4);
        *(volatile uint32_t *)(uintptr_t)a1 = (b1 + 1u) << 2;
        acc &= 0xFFu;
        adj = x1;
    }
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 3);
    if (b3 > 3u) {
        adj -= 8u;
    } else {
        acc |= (b3 << 2);
        x1 = b3 != 0 ? 2u : 1u;
        acc &= 0xFFu;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 12) = (uint8_t)b3;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = x1;
    }
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 4);
    int le1 = b4 <= 1u;
    if (le1) {
        acc |= (b4 << 1);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 13) = (uint8_t)b4;
    }
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 2);
    if (le1)
        acc &= 0xFFu;
    else
        adj -= 0x20u;
    if (b2 <= 1u) {
        x1 = (b2 + 1u) << 2;
        acc |= b2;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8) = x1;
    } else {
        adj -= 0x10u;
    }
    if ((int32_t)adj < 0)
        return adj;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 532) = acc;
    ext_082e7920(a1 + 0x228u, x1, b2, acc);
    *(volatile uint32_t *)(uintptr_t)a0 = a1;
    return adj;
}
