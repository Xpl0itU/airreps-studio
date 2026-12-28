/*
 * clamp_and_store_value__082d591c -- S865 stock function at 0x082d591c.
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

uint32_t ext_082d58c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t clamp_and_store_value__082d591c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_082d58c8(a0, a1, a2, a3);
    uint32_t m = ((uint32_t)((int32_t)v >> 24)) & 0x00FFFFFFu;
    if (m != 0 && m != 0x00FFFFFFu) v = 0x7FFFFFFFu;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x04025B98u + 0x1082u);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x04026BDBu;
    if (b != 0) v = 0x7FFFFFFFu;
    if ((int32_t)v >= (int32_t)w) v = w;
    *(volatile uint32_t *)(uintptr_t)(0x04025B98u + 0x1043u) = v;
    return v;
}
