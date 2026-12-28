/*
 * app_fn_0836258C -- S865 stock function at 0x0836258c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the ITE arms transcribed as the explicit zero/nonzero
 * cases. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the second
 * callee's result, or 0 when the lookup fails.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083472b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0836258c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t idx3 = a1 + (a1 << 1);
    uint32_t slot = 0x14245D34u + (idx3 << 2);
    if (ext_083472b8(slot, idx3, a2, a3) == 0)
        return 0;
    uint32_t v = ext_08346f84(slot, idx3, a2, a3);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 16);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 14) = (uint16_t)h;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 12) =
        (uint8_t)((h != 0) ? 0x00000003u : 0x00000001u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 13) =
        (uint8_t)((a0 << 4) | 0x00000003u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 11) = (uint8_t)0u;
    return v;
}
