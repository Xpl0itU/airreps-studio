/*
 * app_fn_082E5CB0 -- S865 stock function at 0x082e5cb0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's duplicated
 * load-mask-store on the same byte is transcribed twice,
 * as shipped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e5c78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083099b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e5cb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t hdr = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t A = ext_08309bb0(0x30u, 1u, a2, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x04026C30u + 2944) = A;
    uint32_t B = ext_083099b0(0x20u, 1u, a2, 0x04026C30u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)A + 4) = B;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)A + 12) = 0x082E5495u;
    uint32_t C = ext_08309bb0(0x11u, 1u, a2, 0x04026C30u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)A + 16) = C;
    uint32_t last = ext_08309de0(C, hdr, 0x11u, 0x04026C30u);
    if (B == 0)
        return last;
    uint32_t p12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)B + 12);
    uint32_t mb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 11)
                  & ~0xF0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 11) = (uint8_t)mb;
    p12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)B + 12);
    mb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 11) & ~0xF0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 11) = (uint8_t)mb;
    uint32_t D = *(volatile uint32_t *)((uint8_t *)(uintptr_t)B + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)A + 12) = 0x082E5495u;
    *(volatile uint8_t *)(uintptr_t)A = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)A + 8) = 0u;
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 3);
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 4);
    uint32_t sel = ext_082e5c78(b4, (b3 + 1u) & 0xFFu, mb, p12);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)A + 24) = (uint8_t)sel;
    uint32_t cfg = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                         + 268);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)A + 28) =
        (cfg & ~3u) + 8u;
    uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)hdr + 8);
    *(volatile uint32_t *)(uintptr_t)D = w8;
    ext_08309de0(D + 4u, hdr + 12u, 3u, w8);
    ext_082665c0(D + 12u, 0xFFu, 5u, w8);
    uint32_t b7 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 7);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)D + 7) =
        (uint8_t)(b7 & ~1u);
    p12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)B + 12);
    uint32_t h3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 3);
    uint32_t bf = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 8);
    bf = (bf & ~1u) | (h3 & 1u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 8) = (uint8_t)bf;
    p12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)B + 12);
    uint32_t bb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p12 + 8);
    uint32_t mode = (bb & 1u) ? 2u : 1u;
    ext_08309900(mode, mode, bf, bb << 31);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 1672) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 1664) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 1665) = 0u;
    uint32_t E = ext_08309bb0(0x14u, 1u, bf, 0u);
    *(volatile uint16_t *)(uintptr_t)E = 0x14u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)E + 14) =
        (uint16_t)*(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 4);
    uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 5);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)E + 12) = (uint8_t)b5;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)E + 11) =
        (uint8_t)(b5 | ~0x7Fu);
    p12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)B + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p12 + 4) = E;
    uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)hdr + 15);
    uint32_t clz = hw ? (uint32_t)__builtin_clz(hw) : 32u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)A + 20) =
        (uint8_t)(clz >> 5);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)A + 22) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)hdr + 15);
    return E;
}
