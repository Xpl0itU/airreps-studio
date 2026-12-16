/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d48f4 — S705 CM4 image, flash 0x081D48F4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d48f4__081d48f4.c.
 *
 * Original disassembly:
 *   movw.w r3, #0xd48
 *   cmp r0, r3
 *   bls .L81d490a_081d48f4
 *   movs r3, #0
 *   .L81d48fe_081d48f4:
 *   movs r2, #0xf
 *   movs r1, #1
 *   movw.w r0, #0x202
 *   b.w ext_081d1588
 *   .L81d490a_081d48f4:
 *   movs r3, #1
 *   b .L81d48fe_081d48f4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d48f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 <= 0xd48u) {
        r3 = 1;
    } else {
        r3 = 0;
    }
    return ext_081d1588(0x202, 1, 0xf, r3);
}
