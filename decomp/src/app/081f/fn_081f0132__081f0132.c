/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f0132 — S705 CM4 image, flash 0x081F0132, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f0132__081f0132.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081effc4
 *   cbz r0, .L81f0144_081f0132
 *   bl ext_081effc4
 *   subs r0, #0xff
 *   it ne
 *   movne r0, #1
 *   .L81f0144_081f0132:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081effc4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0132(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081effc4(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r0 = ext_081effc4(r0, a1, a2, a3);
    r0 = r0 - 0xff;
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
