/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081efbf6 — S705 CM4 image, flash 0x081EFBF6, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081efbf6__081efbf6.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   bl ext_081ed798
 *   cbz r0, .L81efc04_081efbf6
 *   bl ext_081eaaf8
 *   .L81efc04_081efbf6:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081eaaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed798(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081efbf6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a2;
    r0 = ext_081ed798(r0, a1, a2, a3);
    if (r0 != 0) {
        (void)ext_081eaaf8(r0, a1, a2, a3);
    }
    return 0;
}
