/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d492e — S605 CM4 image, flash 0x081D492E, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d492e__081d492e.c.
 *
 * Original disassembly:
 *   mov r2, r0
 *   cbz r0, .L81d493e_081d492e
 *   movs r3, #0
 *   mov r2, r3
 *   .L81d4936_081d492e:
 *   movs r1, #1
 *   movs r0, #0x12
 *   b.w ext_081d1588
 *   .L81d493e_081d492e:
 *   movs r3, #1
 *   b .L81d4936_081d492e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d492e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r2 = a0;
    uint32_t r3;

    if (a0 == 0) {
        goto L81d493e_081d492e;
    }
    r3 = 0;
    r2 = r3;
L81d4936_081d492e:
    r1 = 1;
    return ext_081d1588(0x12, r1, r2, r3);
L81d493e_081d492e:
    r3 = 1;
    goto L81d4936_081d492e;
}
