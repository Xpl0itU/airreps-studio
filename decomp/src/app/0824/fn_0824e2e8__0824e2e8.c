/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824e2e8 — S705 CM4 image, flash 0x0824E2E8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824e2e8__0824e2e8.c.
 *
 * Original disassembly:
 *   cmp r1, #6
 *   push {r3, lr}
 *   mov r0, r2
 *   bne .L824e2f6_0824e2e8
 *   mov r1, r3
 *   bl ext_0824e258
 *   .L824e2f6_0824e2e8:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824e258(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824e2e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 6) {
        (void)ext_0824e258(a2, a3, a2, a3);
    }
    return 0;
}
