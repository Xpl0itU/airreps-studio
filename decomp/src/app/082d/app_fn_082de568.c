/*
 * app_fn_082DE568 -- S865 stock function at 0x082de568.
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

uint32_t ext_08308bd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082de568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t ret9 = ext_08308bd0(9u, a1, a2, a3);
    const uint32_t d = 0x04297720u;
    const uint32_t b = 0x04025B98u;
    *(volatile uint8_t *)(uintptr_t)(d + 5u) = 0u;
    *(volatile uint8_t *)(uintptr_t)(d + 6u)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 5);
    *(volatile uint8_t *)(uintptr_t)(d + 7u)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 6);
    *(volatile uint8_t *)(uintptr_t)(d + 8u)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 7);
    uint32_t h1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 8);
    *(volatile uint8_t *)(uintptr_t)(d + 4u)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12);
    *(volatile uint16_t *)(uintptr_t)d = (uint16_t)h1;
    *(volatile uint32_t *)(uintptr_t)0x04297350u = d;
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 10);
    *(volatile uint16_t *)(uintptr_t)(d + 2u) = (uint16_t)h2;
    uint32_t sb = (uint32_t)(int32_t)*(volatile int8_t *)(
        (uint8_t *)(uintptr_t)p + 1);
    *(volatile uint8_t *)(uintptr_t)(b + 81u) = (uint8_t)sb;
    *(volatile uint8_t *)(uintptr_t)(b + 4u) = 1u;
    uint32_t h3 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 2);
    *(volatile uint32_t *)(uintptr_t)(b + 72u) = h3;
    *(volatile uint32_t *)(uintptr_t)(b + 76u)
        = (h3 + ret9) & ~0xF0000000u;
    *(volatile uint32_t *)(uintptr_t)(d + 24u) = ret9;
    *(volatile uint8_t *)(uintptr_t)(b + 80u) = 0u;
    *(volatile uint16_t *)(uintptr_t)(b + 38u) = 0u;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 4);
    *(volatile uint32_t *)(uintptr_t)(b + 28u)
        = (ret9 + (b4 << 12)) & ~0xF0000000u;
    *(volatile uint16_t *)(uintptr_t)(b + 10u) = 1u;
    *(volatile uint32_t *)(uintptr_t)(b + 12u) = 0x10000u;
    *(volatile uint8_t *)(uintptr_t)(b + 16u) = 1u;
    /* OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.4): stock's sole
     * exit tail-calls the log veneer 0x8309200 (pop.w,
     * b.w @0x082de5d6) with r0 = a0, r1 = 0, r2 =
     * 0x10000, r3 = the state-block base — the register
     * state the copy sequence leaves; the twin returned
     * a0 and contained no log call at all. */
    return ext_08309200(a0, 0u, 0x10000u, b);
}
