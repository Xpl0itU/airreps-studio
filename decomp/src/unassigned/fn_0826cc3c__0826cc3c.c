/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826cc3c — S705 CM4 image, flash 0x0826CC3C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826cc3c__0826cc3c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0826c93c
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0xc
 *   moveq r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826c93c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826cc3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0826c93c(a0, a1, a2, a3);

    if (r0 != 0)
        r0 = 0xc;
    else
        r0 = 0;
    return r0;
}
