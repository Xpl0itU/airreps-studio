/*
 * app_fn_08303694 -- S865 stock function at 0x08303694.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The body is a fixed initialisation store sequence
 * over one register block, transcribed in the render's
 * order with its exact access widths. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08303694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    *(volatile uint32_t *)(uintptr_t)0x14247BDCu = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BE0u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BE8u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BECu = 0x55000u;
    *(volatile uint32_t *)(uintptr_t)0x14247BFCu = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247C00u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BD0u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BD4u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BC4u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BCCu = 0u;
    *(volatile uint32_t *)(uintptr_t)0x14247BF0u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x14247BD8u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x14247BE4u = 5u;
    *(volatile uint32_t *)(uintptr_t)0x14247BF8u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x14247BF4u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x14247BC8u = 1u;
    *(volatile uint8_t *)(uintptr_t)0x14247BC0u = 1u;
    return a0;
}
