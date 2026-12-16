/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08233f24 — S705 CM4 image, flash 0x08233F24, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08233f24__08233f24.c.
 *
 * Original disassembly:
 *   cmp r1, #1
 *   push {r3, lr}
 *   bne .L8233f2e_08233f24
 *   bl ext_08293a88
 *   .L8233f2e_08233f24:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08293a88(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233f24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 != 1)
        goto L8233f2e_08233f24;
    a0 = ext_08293a88(a0, a1, a2, a3);
L8233f2e_08233f24:
    return a0;
}
