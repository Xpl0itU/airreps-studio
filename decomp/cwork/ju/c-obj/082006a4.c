/*
 * app_fn_082006A4 -- S865 stock function at 0x082006A4.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render works through a
 * block in its frame at offset 944 (the local array below,
 * same offsets) and several of its calls receive whatever
 * the preceding blocks left in the argument registers;
 * those values are tracked explicitly (x3j at the
 * central join, x3t in the tail). Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff6d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f4a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082777dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082778e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082840a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082006a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t fbuf[56];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 56; zp++) *zp = 0;
    uint32_t fbufaddr = (uint32_t)(uintptr_t)fbuf;
    ext_082665c0(fbufaddr + 24u, 0u, 0x14u, a3);
    uint32_t b18 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 18);
    fbuf[42] = (uint8_t)b18;
    uint32_t w32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32);
    *(uint32_t *)(fbuf + 44) = w32;
    *(uint32_t *)(fbuf + 48) = w32;
    ext_081fec5c(0u, a0, 0x14u, w32);
    uint32_t b18v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 18);
    if ((b18v & 0xFDu) == 0) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 44) = b18v & 0xFDu;
        uint32_t b36 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 36);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 36)
            = (uint8_t)(b36 | 2u);
    }
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    uint32_t x3j;
    uint32_t last;
    if (h > 0x8000u) {
        ext_0821f4a4(w8, 1u, 0x14u, h);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 18) = 5u;
        ext_08309260(0x08338C50u, 0x06060A1Fu, 0u, 5u);
        last = ext_081ff8a0(0u, 0x06060A1Fu, 0u, 5u);
        x3j = 5u;
    } else {
        uint32_t v = ext_081fecdc(w8, a0, 0x14u, h);
        if (v == 0) {
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 18) = 4u;
            last = ext_081ff084(0xFFu, 0xFFu, 0x14u, 4u);
            x3j = 4u;
        } else {
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 18) = 5u;
            uint32_t v2 = ext_08221b84(v, a0, 0x14u, 5u);
            if (v2 == 0x40u) {
                last = ext_081ff084(0xFFu, 0xFFu, 0x14u, 5u);
                x3j = 5u;
            } else {
                uint32_t saved6 = ext_0821e998(v2, a0, 0x14u, 5u);
                ext_081ff8a0(0u, a0, 0x14u, 5u);
                ext_08309260(0x08338C50u, 0x06060A7Fu, 0u, 5u);
                *(volatile uint8_t *)(uintptr_t)0x14231F44u = 0u;
                uint32_t w8b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
                uint32_t v4 = ext_0820c214(saved6, w8b, 6u, 0x14231F44u);
                if (v4 == 0) {
                    last = v4;
                } else {
                    uint32_t v5 = ext_081ff3a4(saved6, w8b, 6u, 0x14231F44u);
                    if (v5 <= 3u) {
                        last = v5;
                    } else {
                        last = ext_081ff6d4(0u, w8b, 6u, 0x14231F44u);
                    }
                }
                x3j = 0x14231F44u;
            }
        }
    }
    /* central join (the render's L08200706) */
    last = ext_0820c1e6(fbufaddr + 24u,
                        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8),
                        6u, x3j);
    uint32_t x2t = 6u, x3t = x3j;
    uint32_t b18c = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 18);
    fbuf[43] = (uint8_t)b18c;
    uint32_t w48 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48);
    uint32_t w24 = w48;
    int joined = 0;
    if (w48 != 0) {
        w24 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 24);
        joined = w24 != 0;
    }
    if (!joined) {
        ext_08252344(0xF8210002u, fbufaddr + 24u, 0x14u, 0u);
        last = ext_081ff7fc(0xF8210002u, fbufaddr + 24u, 0x14u, 0u);
        x2t = 0x14u;
        x3t = 0u;
    }
    if (b18v > 3u)
        return last;
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)a1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = w0;
    uint32_t v = ext_08277440(w0, a0 + 0x13u, x2t, x3t);
    if (v == 0x10000004u)
        return v;
    uint32_t p6 = a0 + 0xCu;
    ext_0820c1e6(p6, *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8),
                 6u, x3t);
    ext_081febf4(1u, a0, 2u, x3t);
    uint32_t g1 = *(volatile uint32_t *)(uintptr_t)0x14231F50u;
    uint32_t bb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)g1 + 2);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)g1 + 2) = (uint8_t)(bb + 1u);
    uint32_t g2 = *(volatile uint32_t *)(uintptr_t)0x14231F50u;
    uint32_t b2v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)g2 + 2);
    uint32_t b0v = *(volatile uint8_t *)(uintptr_t)g2;
    *(uint32_t *)(fbuf + 0) = b0v;
    ext_08309260(0x08338C50u, 0x06060ACBu, 2u, b2v);
    uint32_t vd = ext_081fecdc(p6, 0x06060ACBu, 2u, b2v);
    if (vd != 0) {
        uint32_t b36 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 36);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 36)
            = (uint8_t)(b36 | 2u);
    } else {
        ext_082777dc(0x400u, 0x12u, 2u, b2v);
        ext_082778e0(*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8),
                     0x1F40u, 2u, b2v);
        uint32_t w12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
        ext_08309260(0x08338C50u, 0x06060B13u, 1u, w12);
        uint32_t v9 = ext_0821f954(p6, fbufaddr + 12u, 1u, w12);
        if (v9 != 0) {
            *(uint16_t *)(fbuf + 24) = 7u;
            *(uint32_t *)(fbuf + 20) = p6;
            *(uint32_t *)(fbuf + 28) = 0x0830FB12u;
            *(uint32_t *)(fbuf + 32) = p6;
            ext_082840a4(fbufaddr + 20u, fbufaddr + 12u, 1u, 0x0830FB12u);
        }
    }
    return ext_082011d4(0x88040001u, 10u, 0x08200391u, 0u);
}
