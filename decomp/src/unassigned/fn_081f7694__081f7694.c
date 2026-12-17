/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f7694 — S605 CM4 image, flash 0x081F7694, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f7694__081f7694.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cbz r0, .L81f76ae_081f7694
 *   bl ext_081f7840
 *   mov r4, r0
 *   cbz r0, .L81f76ac_081f7694
 *   bl ext_081f7830
 *   mov r0, r4
 *   bl ext_081f77a2
 *   movs r0, #0
 *   .L81f76ac_081f7694:
 *   pop {r4, pc}
 *   .L81f76ae_081f7694:
 *   movs r0, #3
 *   b .L81f76ac_081f7694
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f77a2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7840(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 3;
    }
    uint32_t r0 = ext_081f7840(a0, a1, a2, a3);
    uint32_t r4 = r0;
    if (r0 == 0) {
        return r0;
    }
    (void)ext_081f7830(r0, a1, a2, a3);
    r0 = r4;
    r0 = ext_081f77a2(r0, a1, a2, a3);
    r0 = 0;
    return r0;
}
