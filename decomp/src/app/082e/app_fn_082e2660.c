/*
 * app_fn_082E2660 -- S865 stock function at 0x082e2660.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Derives a slot index from the
 * byte at field-2 (field = record + its first halfword),
 * copies 5 units from field+1 into the slot at
 * 0x04026C30 + 0x170*index + 0x172A via ext_08309de0,
 * mirrors the halfword at field+6 into the companion
 * slot at +0x1728, and returns the copy result. Entry
 * a1/a2/a3 are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e2660(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t field = rec + *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t idx = (*(volatile uint8_t *)(uintptr_t)(field - 2) - 5u) & 0xFFu;
    uint32_t off = 0x170u * idx;
    uint32_t res = ext_08309de0(0x04026C30u + off + 0x1720u + 0xAu, field + 1, 5, idx);
    *(volatile uint16_t *)(uintptr_t)(0x04026C30u + off + 0x1728u) =
        *(volatile uint16_t *)(uintptr_t)(field + 6);
    return res;
}
