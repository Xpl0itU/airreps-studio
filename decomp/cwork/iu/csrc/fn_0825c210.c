/*
 * app_fn_0825C210 -- S865 stock function at 0x0825C210.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render seeds a two-word
 * block in its frame at offset 968 and passes its halves
 * to the calls; the local array below is the same
 * construction (offsets from the array base). Several
 * calls receive the unmasked sum h6 + 0xF0 in the fourth
 * register while the masked forms go elsewhere, as
 * written. Proof is the fw-opt adjudication of this source
 * (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e6474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259ef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825bdb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c01c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825c210(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0825bdb8(a0, a1, a2, a3);
    if (v == 0)
        return ext_08309260(0x08339008u, 0x060B7F7Au, v, a3);
    uint8_t fbuf[16];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 16; zp++) *zp = 0;
    uint32_t fbufaddr = (uint32_t)(uintptr_t)fbuf;
    *(uint32_t *)(fbuf + 0) = 0x00040004u;
    *(uint32_t *)(fbuf + 4) = 0u;
    ext_081e6474(0xF203u, fbufaddr + 4u, v, 0x00040004u);
    uint32_t h6 = *(uint16_t *)(fbuf + 4);
    uint32_t s16v = (h6 + 0xDEu) & 0xFFFFu;
    uint32_t x8 = (h6 + 0xF0u) & 0xFFFFu;
    uint32_t p4 = ext_083096b0(x8, fbufaddr + 4u, v, h6 + 0xF0u);
    uint32_t x11 = (h6 + 0xE5u) & 0xFFFFu;
    if (p4 == 0)
        return p4;
    ext_082665c0(p4, 0u, x8, h6 + 0xF0u);
    ext_08309de0(p4, fbufaddr, 4u, h6 + 0xF0u);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p4 + 7)
        = (uint16_t)(h6 + 0xE7u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 9) = 8u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 4) = 0x1Du;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 5) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 6) = 2u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 10) = 0u;
    ext_0825c01c(1u, p4 + 0xBu, x11, h6 + 0xF0u);
    uint32_t x11b = (h6 + 0xE9u) & 0xFFFFu;
    ext_08259ef4(a0, p4, x8, h6 + 0xF0u);
    ext_08309090(p4, p4, x8, h6 + 0xF0u);
    p4 = ext_083096b0(x11b, p4, x8, h6 + 0xF0u);
    if (p4 == 0)
        return p4;
    ext_082665c0(p4, 0u, x11b, h6 + 0xF0u);
    ext_08309de0(p4, fbufaddr, 4u, h6 + 0xF0u);
    uint32_t h6b = h6 + 0xE0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 9) = 4u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 4) = 0x1Du;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 5) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 6) = 2u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p4 + 7) = (uint16_t)h6b;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p4 + 10) = 0u;
    ext_0825c01c(0u, p4 + 0xBu, s16v, 4u);
    ext_08259ef4(a0, p4, x11b, 4u);
    return ext_08309090(p4, p4, x11b, 4u);
}
