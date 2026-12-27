/*
 * app_fn_083616C0 -- S865 stock function at 0x083616C0.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render builds its block
 * in its frame at offset 960 and passes addresses inside
 * it to the calls; the local array below is the same
 * construction (offsets from the array base). The two
 * early exits return the second call's result, as the
 * render leaves it in r0. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834bc10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834c2fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e814(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083616c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t b325 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 325);
    if (b325 == 0xFFu)
        return a0;
    uint8_t buf[48];
    for (volatile uint8_t *zp = buf; zp < buf + 48; zp++) *zp = 0;
    uint32_t bufaddr = (uint32_t)(uintptr_t)buf;
    uint32_t w216 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 216);
    ext_0835e814(w216 + 0x6Cu, bufaddr + 8u, a2, b325);
    uint32_t v = ext_0835ea44(a0 + 0x90u, bufaddr + 8u, bufaddr + 16u, b325);
    uint32_t cnt = *(uint32_t *)(buf + 16);
    if (cnt > 3u)
        return v;
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    if ((b1 & 0x10u) != 0)
        return v;
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 216);
    uint32_t w112 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 112);
    uint32_t h108 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 108);
    *(uint16_t *)(buf + 36) = (uint16_t)h108;
    *(uint32_t *)(buf + 32) = w112;
    *(uint32_t *)(buf + 40) = 2u;
    *(uint16_t *)(buf + 44) = 0x04E2u;
    v = ext_0835ea44(a0 + 0x90u, bufaddr + 32u, bufaddr + 24u, 0x04E2u);
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    v = ext_0834bc10(b3, bufaddr + 32u, bufaddr + 24u, 0x04E2u);
    uint32_t b3b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    *(uint32_t *)(buf + 0) = b3b;
    v = ext_0834c2fc(bufaddr + 24u, bufaddr + 32u, a0 + 0x90u, bufaddr + 40u);
    uint32_t b1b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1)
        = (uint8_t)(b1b | 0x10u);
    return v;
}
