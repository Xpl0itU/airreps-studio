/*
 * app_fn_082B3E56 -- S865 stock function at 0x082b3e56.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 *
 * Task OI (2026-12-31): stock's exit is the submit tail:
 * after the halfword store it sets r0 = the buffer (entry
 * a0), r1 = 2 and tail-branches (pop {r4, r5, r6, lr};
 * b.w) to the submit-record callee 0x082d11a0, with r2 = 5
 * and r3 = the buffer length (the copy call's register
 * state, preserved across it). The render returned the
 * buffer instead; restored here (NX-OA §3).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b3e56(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
    ext_082cf634(b, 1u, 8u, a0);
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a2;
    uint32_t end = a0 + len;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + len) = 1u;
    ext_08309de0(end + 1u, a1 + 0x51u, 5u, len);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 102);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 6) = (uint16_t)h;
    return ext_082d11a0(a0, 2u, 5u, len);
}
