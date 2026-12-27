/*
 * app_fn_08361AB4 -- S865 stock function at 0x08361AB4.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render builds its block
 * in its frame at offset 976 and passes addresses inside
 * it to the calls; the local array below is the same
 * construction (offsets from the array base; the first
 * argument of the ext_0835e7b8 call is the address of the
 * a3 slot it stores at entry, base + 44). The shift
 * helper is not needed: both of the render's sh_lsr uses
 * shift by 5 with the carry-out feeding no consumer.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364954(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08361ab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t buf[48];
    for (volatile uint8_t *zp = buf; zp < buf + 48; zp++) *zp = 0;
    uint32_t bufaddr = (uint32_t)(uintptr_t)buf;
    *(uint32_t *)(buf + 0) = a0;
    *(uint32_t *)(buf + 4) = a1;
    *(uint32_t *)(buf + 8) = a2;
    *(uint32_t *)(buf + 12) = a3;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)a1;
    *(uint32_t *)(buf + 44) = a3;
    ext_08364954(p, a1, a2, a3);
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 8) = (uint8_t)(b0 & 0x3Fu);
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint32_t t = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 8);
    t = (t & ~1u) | ((b2 >> 5) & 1u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 8) = (uint8_t)t;
    b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    t = t & 0xFFu;
    t = (t & ~2u) | (((b2 >> 5) << 1) & 2u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 8) = (uint8_t)t;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 1632u);
    *(uint32_t *)(buf + 0) = w;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)(0xB0010000u + 1636u);
    *(uint16_t *)(buf + 4) = (uint16_t)h;
    ext_0835e7b8(bufaddr + 44u, bufaddr, bufaddr + 8u, h);
    int32_t sb = (int32_t)(*(volatile int8_t *)(uintptr_t)a0);
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)a0;
    uint32_t mult = sb < 0 ? 0x12Cu : 0x1Eu;
    uint32_t prod = ((w0 >> 8) & 0x1FFFu) * mult;
    ext_0835e6c4(prod, bufaddr + 8u, bufaddr + 8u, (w0 >> 8) & 0x1FFFu);
    uint32_t v8 = *(uint32_t *)(buf + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = v8;
    uint32_t o0 = *(uint32_t *)(buf + 8);
    uint32_t o1 = *(uint32_t *)(buf + 12);
    uint32_t h12 = *(uint16_t *)(buf + 12);
    *(volatile uint16_t *)(uintptr_t)a2 = (uint16_t)h12;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 12) = o0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16) = o1;
    return o0;
}
