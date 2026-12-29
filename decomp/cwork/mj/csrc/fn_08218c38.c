/*
 * app_fn_08218C38 -- S865 stock function at 0x08218c38.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08218c38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint8_t *s = (const uint8_t *)(uintptr_t)a1;
    uint8_t *d = (uint8_t *)(uintptr_t)a0;
    uint32_t b6 = *(const volatile uint8_t *)(s + 6);
    *(volatile uint8_t *)(d + 0) = 2u;
    *(volatile uint8_t *)(d + 4) = (uint8_t)(b6 >> 7);
    uint32_t b3 = *(const volatile uint8_t *)(s + 3);
    *(volatile uint8_t *)(d + 6) = (uint8_t)((b3 >> 1) & 0x7Fu);
    uint32_t b5 = *(const volatile uint8_t *)(s + 5);
    *(volatile uint8_t *)(d + 7) = (uint8_t)(b5 & 0xFu);
    uint32_t b5b = *(const volatile uint8_t *)(s + 5);
    uint32_t b4 = *(const volatile uint8_t *)(s + 4);
    uint32_t w = (b5b >> 4) | (b4 << 4);
    *(volatile uint16_t *)(d + 8) = (uint16_t)w;
    uint32_t b6b = *(const volatile uint8_t *)(s + 6);
    uint32_t b7 = *(const volatile uint8_t *)(s + 7);
    uint32_t b8 = *(const volatile uint8_t *)(s + 8);
    uint32_t v = (b7 << 8) | ((b6b & 0x7Fu) << 16) | b8;
    *(volatile uint32_t *)(d + 12) = v;
    return ext_08309260(0x08339484u, 0x0607BD3Eu, 5u, b6 >> 7);
}
