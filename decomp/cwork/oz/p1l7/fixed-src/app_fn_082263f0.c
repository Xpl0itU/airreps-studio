/*
 * app_fn_082263F0 -- S865 stock function at 0x082263f0.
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

uint32_t ext_081e0c2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08226388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082263bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309760(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082263f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x1423520Cu;
    uint32_t cur = g;
    if (g == 0) {
        cur = ext_08309760(1u, a1, a2, g);
        *(volatile uint32_t *)(uintptr_t)0x1423520Cu = cur;
    }
    ext_08226388(cur, a1, a2, a3);
    /* OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.1): stock has no return
     * exit — after the 0x81e0c2c call it tail-calls the sibling
     * initialiser 0x82263bc (b.w @0x08226418), whose 0/-1 result
     * is the record's return. The twin returned the 0x81e0c2c
     * result. Tail-entry: r0 = that result, r1 = a1, r2 = a2,
     * r3 = a3 (restored by stock's pop); the target reads no
     * entry register (it loads its own r0), so all are
     * stock-state carries. Call-and-return form: the runner
     * abstracts the candidate BL exactly as stock's tail body
     * is executed, and the compiled exit reproduces stock's
     * tail form. */
    uint32_t res = ext_081e0c2c(a0, a1, a2, a3);
    return ext_082263bc(res, a1, a2, a3);
}
