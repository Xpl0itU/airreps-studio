/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828caf8 — S605 CM4 image, flash 0x0828CAF8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828caf8__0828caf8.c.
 *
 * Original disassembly:
 *   mov r3, r0
 *   cmp r3, #0x40
 *   mov r0, r1
 *   mov r1, r2
 *   bne .L828cb06_0828caf8
 *   b.w ext_0828c990
 *   .L828cb06_0828caf8:
 *   cmp r3, #0x20
 *   bne .L828cb0e_0828caf8
 *   b.w ext_0828c9ec
 *   .L828cb0e_0828caf8:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828c990(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c9ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828caf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r3 = r0;
    r0 = r1;
    r1 = r2;
    if (r3 != 0x40) {
        goto L828cb06_0828caf8;
    }
    return ext_0828c990(r0, r1, r2, r3);
L828cb06_0828caf8:
    if (r3 != 0x20) {
        goto L828cb0e_0828caf8;
    }
    return ext_0828c9ec(r0, r1, r2, r3);
L828cb0e_0828caf8:
    return 0;
}
