/*
 * app_fn_082827A8 -- S865 stock function at 0x082827a8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082827a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sum = a1 + a3;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + -4);
    if ((w & ~0xC0000000u) <= sum)
        ext_081fc2e4(0x0830F7ACu, 0x06029882u, 4u, a0);
    uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + -4)
                  & ~0xC0000000u;
    if (sum >= w2)
        ext_081fc7fc(0u, 0x060DF461u + 0x45u, 0x060DF461u, 0x29Au);
    /* Task OY-B: re-applied OC P1B fix (was reverted) — stock
       ends with an unconditional tail call to 0x08283798
       (a0+a1, a2, a3, w2). Task OZ P2-B correction: OC's fix
       text dropped the conditional 0x081fc7fc call above; the
       directed leg (p2b/directed-082827a8-prefix.log) shows
       stock's call is observable (win_04000000 writes differ),
       so it is restored here exactly as in the pre-OC twin. */
    return ext_08283798(a0 + a1, a2, a3, w2);
}
