/*
 * app_fn_081D4768 -- S865 stock function at 0x081d4768.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame store of the result halfword
 * is register-save scaffolding (no pointer to the
 * frame escapes); it is dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4bb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d4768(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t d = (a0 - 0x9C4u) & 0xFFFFu;
    if (d > 0x79Eu)
        /* OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.6): stock's
         * out-of-range exit tail-calls the log veneer
         * 0x8309e10 (pop.w, b.w @0x081d4788) with r0 =
         * 0x08339318, r1 = 0x06007F36, r2 = 1, r3 = a0;
         * the twin returned the veneer's first argument. */
        return ext_08309e10(0x08339318u, 0x06007F36u, 1u, a0);
    uint32_t t = ext_081d4730(a0, a1, 0x79Eu, d);
    uint32_t v = ext_081d4bb8(t & 0xFFFFu, 0u, 0x3FFu, d);
    uint32_t w = v & 0xFFFFu;
    ext_081d1588(0x302u, 0x3FFu, 0u, w);
    /* OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.6 + §5 note 3):
     * stock passes w as the in-range log call's fifth,
     * stack-passed argument (str r5, [sp] @0x081d47b2)
     * and calls by BL; the twin dropped the argument,
     * and the bare return let the compiler sibling-call
     * the veneer (K5 §4.3). Pass w as the fifth argument,
     * bind the result and take a volatile post-call
     * frame reload (P1-H form). */
    uint32_t _frame[4];
    _frame[0] = w;
    uint32_t res = ext_08309260(0x08339318u, 0x06007F83u, 2u, a0, w);
    (void)*(volatile uint32_t *)(_frame + 0);
    return res;
}
