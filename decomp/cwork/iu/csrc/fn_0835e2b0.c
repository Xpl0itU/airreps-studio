/*
 * app_fn_0835E2B0 -- S865 stock function at 0x0835e2b0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. Nine initialisation calls thread
 * the result register in order; the return value is the
 * word read back from the register block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834b5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834bb7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834d450(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834e8bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834ee48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835dffc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ef0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366038(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083668c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835e2b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r = ext_083668c8(a0, a1, a2, a3);
    r = ext_0835dffc(r, a1, a2, a3);
    r = ext_0835ef0c(r, a1, a2, a3);
    r = ext_0834b5e0(r, a1, a2, a3);
    r = ext_0834e8bc(r, a1, a2, a3);
    r = ext_08366038(r, a1, a2, a3);
    r = ext_0834ee48(r, a1, a2, a3);
    r = ext_0834d450(r, a1, a2, a3);
    r = ext_0834bb7c(r, a1, a2, a3);
    return *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0402445Cu + 16);
}
