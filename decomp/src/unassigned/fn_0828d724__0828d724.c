/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828d724 — S705 CM4 image, flash 0x0828D724, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828d724__0828d724.c.
 *
 * Original disassembly:
 *   cbnz r1, .L828d72c_0828d724
 *   movs r1, #0x17
 *   .L828d728_0828d724:
 *   b.w ext_082766b8
 *   .L828d72c_0828d724:
 *   movs r1, #0x1b
 *   b .L828d728_0828d724
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082766b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    if (r1 != 0) {
        goto L828d72c_0828d724;
    }
    r1 = 0x17;
L828d728_0828d724:
    return ext_082766b8(a0, r1, a2, a3);
L828d72c_0828d724:
    r1 = 0x1b;
    goto L828d728_0828d724;
}
