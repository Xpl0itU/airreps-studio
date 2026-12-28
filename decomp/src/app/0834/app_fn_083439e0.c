/*
 * app_fn_083439E0 -- S865 stock function at 0x083439e0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame cell at +996 is passed to ext_08342dd8
 * by pointer and reloaded for ext_08342e1c, so it
 * is modelled as an address-taken local. The
 * argument register r3 is tracked explicitly
 * (r3v) into the final call.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342dd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08342e1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083431e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083439e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    const uint32_t b = 0xA2020000u;
    uint32_t cell = 0;
    ext_08342dd8((uint32_t)(uintptr_t)&cell, a1, a2, a3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(b + 1028u);
    w = (w & ~0x00010000u) | 0u;
    *(volatile uint32_t *)(uintptr_t)(b + 1028u) = w;
    w = *(volatile uint32_t *)(uintptr_t)(b + 1028u) | 0x01000000u;
    *(volatile uint32_t *)(uintptr_t)(b + 1028u) = w;
    w = *(volatile uint32_t *)(uintptr_t)(b + 1028u);
    w = (w & ~0x01000000u) | 0u;
    *(volatile uint32_t *)(uintptr_t)(b + 1028u) = w;
    *(volatile uint32_t *)(uintptr_t)(b + 548u) = a1 + (a0 << 8);
    w = *(volatile uint32_t *)(uintptr_t)(b + 1024u);
    w = (w & ~0x001FFFFFu) | (a2 & 0x001FFFFFu);
    *(volatile uint32_t *)(uintptr_t)(b + 1024u) = w;
    w = *(volatile uint32_t *)(uintptr_t)(b + 1028u) | 0x00010000u;
    *(volatile uint32_t *)(uintptr_t)(b + 1028u) = w;
    uint32_t r3v = w;
    ext_08342e1c(cell, a1, a2, r3v);
    uint32_t arg;
    if (a0 == 1u) arg = 0x64u;
    else arg = ((a0 - 4u) <= 2u) ? 0x64u : 5u;
    ext_083431e4(arg, a1, a2, r3v);
    while ((*(volatile uint32_t *)(uintptr_t)(b + 1028u) & 0x80u) != 0) {
    }
    return *(volatile uint32_t *)(uintptr_t)(b + 1036u);
}
