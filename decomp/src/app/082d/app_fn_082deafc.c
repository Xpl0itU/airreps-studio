/*
 * app_fn_082DEAFC -- S865 stock function at 0x082deafc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082dea28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082deafc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t end = len + a0;
    uint32_t idx = *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 2);
    uint32_t slot = 0x1B4u * idx + 0x04025B98u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 1552);
    ext_082dea28(w, 0x1B4u, 0x04025B98u, slot);
    /* Task OY-B: re-applied OC P1D fix (was reverted) — stock
       ends with a tail call to thunk 0x08309200. */
    return ext_08309200(a0, 0u, 0x04025B98u, slot);
}
