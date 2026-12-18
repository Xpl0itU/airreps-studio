/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08281a84 — S705 CM4 image, flash 0x08281A84, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08281a84__08281a84.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08281a80
 *   ldr r3, [pc, #8]
 *   cmp r0, #0
 *   it eq
 *   moveq r0, r3
 *   pop {r3, pc}
 *   .word 0x08325148  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281a80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281a84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08281a80(a0, a1, a2, a3);
    uint32_t r3 = 0x08325148;
    if (r0 == 0)
        r0 = r3;
    return r0;
}
