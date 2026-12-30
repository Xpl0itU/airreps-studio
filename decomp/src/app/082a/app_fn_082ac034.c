/*
 * app_fn_082AC034 -- S865 stock function at 0x082ac034.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Returns a1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac034(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a1;
    uint32_t end = a1 + len;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + len) = 7u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 2) = (uint8_t)a0;
    ext_08309de0(end + 3u, a2 + 6u, 6u, end);
    return ext_082bba60(a1, a2, 6u, end);
}
