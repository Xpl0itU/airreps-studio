/*
 * app_fn_082DCD38 -- S865 stock function at 0x082dcd38.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. Each IT arm is the unsigned <= test noted inline.
 * The last counter's ITE returns the untruncated stored
 * value (the loaded halfword or halfword + 1), as
 * rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082dcd38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t C = 0x14245CE8u;
    uint32_t h;
    h = *(volatile uint16_t *)(uintptr_t)C;
    if (a0 <= 4u)
        h += 1u;
    *(volatile uint16_t *)(uintptr_t)C = (uint16_t)h;
    h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 2);
    if ((a0 - 0x16u) <= 1u)
        h += 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 2) = (uint16_t)h;
    h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 4);
    if ((a0 - 0x18u) <= 1u)
        h += 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 4) = (uint16_t)h;
    h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 6);
    if (a0 == 7u)
        h += 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 6) = (uint16_t)h;
    h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 8);
    uint32_t out = (a0 > 0x1Du) ? h : h + 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)C + 8) = (uint16_t)out;
    return out;
}
