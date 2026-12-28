/*
 * enable_six_hw_channels__082ddb98 -- S865 stock function at 0x082ddb98.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The six enable bytes are stored in
 * the render's order. The return value is the second
 * callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082dde84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t enable_six_hw_channels__082ddb98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t u = ext_082dde84(a0, a1, a2, a3);
    uint32_t v = ext_08308ec0(u, a1, a2, a3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 962) =
        (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 890) =
        (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 970) =
        (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 898) =
        (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 978) =
        (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0xB0010000u + 906) =
        (uint8_t)1u;
    return v;
}
