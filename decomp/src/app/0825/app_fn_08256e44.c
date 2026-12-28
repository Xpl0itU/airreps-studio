/*
 * app_fn_08256E44 -- S865 stock function at 0x08256e44.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The destination slot is the table
 * base plus 0x1C times the first argument; the field
 * copies are transcribed in the render's order. The
 * return value is the halfword copied to slot + 8, as
 * the render leaves it in the return register.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08256e44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = 0x1423B058u + 0x0000001Cu * a0;
    *(volatile uint32_t *)(uintptr_t)slot =
        *(volatile uint32_t *)(uintptr_t)a2;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)slot + 6) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 20) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 12);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 6);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)slot + 8) = (uint16_t)h;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)slot + 16) = (uint8_t)a3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 12) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 8);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)slot + 24) = (uint8_t)0u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)slot + 4) = (uint16_t)a1;
    return h;
}
