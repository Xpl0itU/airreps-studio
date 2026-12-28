/*
 * init_fixed_struct_fields__082d52e8 -- S865 stock function at 0x082d52e8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the clear
 * callee's result, unchanged by the field writes.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t init_fixed_struct_fields__082d52e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint32_t u = ext_082665c0(0x142451B4u, 0u, 0x00000114u, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x142451B4u + 16) =
        0x0030EA60u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x142451B4u + 66) =
        (uint16_t)0x000000FFu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x142451B4u + 20) =
        (uint16_t)0x000000C0u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                        + 260);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x142451B4u + 8) =
        (w / 0x000000C0u) * 0x000000C0u;
    return u;
}
