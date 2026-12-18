/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f0172 — S605 CM4 image, flash 0x081F0172, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f0172__081f0172.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081f0004
 *   cbz r0, .L81f0184_081f0172
 *   bl ext_081f0004
 *   subs r0, #0xff
 *   it ne
 *   movne r0, #1
 *   .L81f0184_081f0172:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0004(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0172(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081f0004(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r0 = ext_081f0004(r0, a1, a2, a3);
    if ((r0 - 0xff) != 0) {
        r0 = 1;
    }
    return r0;
}
