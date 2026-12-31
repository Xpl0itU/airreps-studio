/*
 * app_fn_082D901C -- S865 stock function at 0x082d901c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Two volatile loads whose
 * values only fed frame slots are kept as loads.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d901c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t base = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 216);
    (void)*(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 52);
    (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 56);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                          + 1556);
    /* Task OY-B: re-applied OC P1C fix (was reverted) — stock
       takes 0x081fd344's return value v and tail-calls thunk
       0x08309650 (v, 0x060CDA66, 3, w & 0xFFFF). */
    uint32_t v = ext_081fd344(1u, 0x060CDA66u, 3u, w & 0xFFFFu);
    return ext_08309650(v, 0x060CDA66u, 3u, w & 0xFFFFu);
}
