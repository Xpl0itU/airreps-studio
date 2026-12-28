/*
 * init_hw_limit_registers__082dde84 -- S865 stock function at 0x082dde84.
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

uint32_t init_hw_limit_registers__082dde84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t b1 = 0xB0010000u;
    const uint32_t b2 = 0x14245FFCu;
    *(volatile uint16_t *)(uintptr_t)(b1 + 440u) = 0x1Cu;
    *(volatile uint16_t *)(uintptr_t)(b1 + 444u) = 0x18u;
    *(volatile uint16_t *)(uintptr_t)(b2 + 12u) = 0x18u;
    *(volatile uint16_t *)(uintptr_t)(b1 + 452u) = 0x2A4u;
    *(volatile uint16_t *)(uintptr_t)(b2 + 14u) = 0x2A4u;
    *(volatile uint16_t *)(uintptr_t)(b1 + 460u) = 0xB30u;
    *(volatile uint16_t *)(uintptr_t)(b2 + 16u) = 0xB30u;
    *(volatile uint32_t *)(uintptr_t)(b1 + 448u) = 0u;
    *(volatile uint32_t *)(uintptr_t)b2 = 0u;
    *(volatile uint32_t *)(uintptr_t)(b1 + 456u) = 0u;
    *(volatile uint32_t *)(uintptr_t)(b2 + 4u) = 0u;
    *(volatile uint32_t *)(uintptr_t)(b1 + 464u) = 0u;
    *(volatile uint32_t *)(uintptr_t)(b2 + 8u) = 0u;
    *(volatile uint8_t *)(uintptr_t)(b1 + 468u) = 7u;
    return a0;
}
