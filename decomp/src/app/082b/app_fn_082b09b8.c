/*
 * app_fn_082B09B8 -- S865 stock function at 0x082b09b8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the second
 * argument, as the render's tail leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b09b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    ext_082cf634(a0, 0x00000001u, 0x00000011u, a1);
    uint32_t h = *(volatile uint16_t *)(uintptr_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + h) = (uint8_t)0x7Bu;
    ext_08309de0(a1 + h + 1, 0x142423B4u, 0x00000010u, h);
    return ext_082d11a0(a1, 2u, 0x10u, h);
}
