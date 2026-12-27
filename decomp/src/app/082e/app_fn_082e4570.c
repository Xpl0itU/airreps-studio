/*
 * app_fn_082E4570 -- S865 stock function at 0x082E4570.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render builds a block in
 * its frame at offset 944 and passes addresses inside it
 * to three calls; the local array below is the same
 * construction (offsets from the array base). The entry
 * division is the render's own conditional expression
 * (divisor zero yields zero), and the two arms at the byte
 * at a2 + 40 differ in the ext_08309de0 source and in how
 * the value stored at a2 + 50 is formed, as written.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a240(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e4570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t w128 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 128);
    uint32_t x1;
    if (w128 >= 0x1E0u)
        x1 = 1u;
    else
        x1 = w128 ? (0x1E0u / w128) : 0u;
    uint32_t pp = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)pp + 10);
    uint32_t sum = h + x1;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a3 + 16) = (uint16_t)sum;
    uint8_t fbuf[48];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 48; zp++) *zp = 0;
    uint32_t fbufaddr = (uint32_t)(uintptr_t)fbuf;
    ext_08309430(a1, x1, fbufaddr + 16u, sum);
    uint32_t v = ext_08309f80(a2 + 0x40u, fbufaddr + 16u, fbufaddr + 16u, sum);
    uint32_t h54 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 54);
    uint32_t prod = h54 * 0x4E2u;
    uint32_t q = prod ? (v / prod) : 0u;
    uint32_t q6 = (q + 1u) & 0xFFFFu;
    uint32_t w64 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 64);
    *(uint32_t *)(fbuf + 32)
        = (w64 + ((h54 * q6) << 2)) & ~0xF0000000u;
    uint32_t h68 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 68);
    *(uint16_t *)(fbuf + 36) = (uint16_t)h68;
    uint32_t p32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(uint32_t *)(fbuf + 40)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p32 + 24);
    uint32_t h20 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p32 + 20);
    *(uint16_t *)(fbuf + 44) = (uint16_t)h20;
    ext_0830a240(fbufaddr + 32u, fbufaddr + 40u, fbufaddr + 24u, h20);
    uint32_t saved9 = ext_08309f80(fbufaddr + 16u, fbufaddr + 24u,
                                   fbufaddr + 24u, h20);
    ext_08309c90(saved9, a3 + 0x12u, fbufaddr + 24u, h20);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a3 + 20) = (uint16_t)h54;
    uint32_t p32b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a3 + 27)
        = *(volatile uint32_t *)(uintptr_t)p32b;
    uint32_t p32c = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a3 + 31)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p32c + 4);
    uint32_t p32d = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a3 + 32)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p32d + 5);
    uint32_t p32e = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a3 + 33)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p32e + 6);
    uint32_t b40 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 40);
    uint32_t t3;
    if (b40 == 2u) {
        ext_08309de0(a3 + 0x16u, a2 + 0x29u, 5u, b40);
        uint32_t h46 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 46);
        t3 = h46 + 0xAu;
    } else {
        uint32_t p32f = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
        ext_08309de0(a3 + 0x16u, p32f + 0xCu, 5u, b40);
        uint32_t p32g = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
        t3 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p32g + 10) + q6;
    }
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 50) = (uint16_t)t3;
    uint32_t h37 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a3 + 37);
    if (h37 != 0)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 48) = 1u;
    *(uint32_t *)(fbuf + 8) = saved9;
    uint32_t p32h = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    *(uint32_t *)(fbuf + 4)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p32h + 10);
    uint32_t h50 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 50);
    *(uint32_t *)(fbuf + 0) = h50;
    ext_081fd344(1u, 0x060D2171u, 4u,
                 *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 48));
    uint32_t b40b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a2 + 40);
    uint32_t b26 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a3 + 26);
    *(uint32_t *)(fbuf + 4) = b40b;
    *(uint32_t *)(fbuf + 0)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a3 + 22);
    uint32_t last = ext_081fd344(1u, 0x060D21D0u, 3u, b26 & 0x1Fu);
    uint32_t p168 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 168);
    uint32_t b26b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a3 + 26);
    uint32_t bb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p168 + 32) >> 5;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a3 + 26)
        = (uint8_t)((b26b & ~0xE0u) | ((bb << 5) & 0xE0u));
    uint32_t p32i = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 32);
    q6 += *(volatile uint16_t *)((uint8_t *)(uintptr_t)p32i + 10);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a3 + 34) = (uint16_t)q6;
    return last;
}
