/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 126 seeded input cases (2 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828cb12 — S605 CM4 image, flash 0x0828CB12, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828cb12__0828cb12.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   .L828cb14_0828cb12:
 *   adds r3, #1
 *   cmp r3, r1
 *   bhs .L828cb1c_0828cb12
 *   cbnz r0, .L828cb1e_0828cb12
 *   .L828cb1c_0828cb12:
 *   bx lr
 *   .L828cb1e_0828cb12:
 *   ldr r0, [r0]
 *   b .L828cb14_0828cb12
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828cb12(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3 = 0;
L828cb14_0828cb12:
    r3 = r3 + 1;
    if (r3 >= r1) {
        goto L828cb1c_0828cb12;
    }
    if (r0 != 0) {
        goto L828cb1e_0828cb12;
    }
L828cb1c_0828cb12:
    return r0;
L828cb1e_0828cb12:
    r0 = *(uint32_t *)(uintptr_t)r0;
    goto L828cb14_0828cb12;
}
