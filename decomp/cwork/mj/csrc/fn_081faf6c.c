/*
 * app_fn_081FAF6C -- S865 stock function at 0x081faf6c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 988
 * is filled from the constant table and passed to the
 * final callee. When the state word is already set the
 * first callee's result is returned directly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081faf6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t s = ext_081fa5d4(a0, a1, a2, a3);
    if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)0x142313B0u + 16) != 0)
        return s;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    *(volatile uint32_t *)(uintptr_t)rec =
        *(volatile uint32_t *)(uintptr_t)0x0830A5A0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 4) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830A5A0u + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 8) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830A5A0u + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 12) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830A5A0u + 12);
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830A5A0u
                                         + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 16) = w4;
    return ext_08309de0(0x142313B0u, rec, 0x00000014u, w4);
}
