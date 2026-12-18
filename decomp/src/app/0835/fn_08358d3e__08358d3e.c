/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08358d3e — S705 CM4 image, flash 0x08358D3E, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08358d3e__08358d3e.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r1
 *   mov r4, r2
 *   bl ext_08358c10
 *   adds r4, #9
 *   add r0, r4
 *   rsb.w r5, r5, #3
 *   uxth r0, r0
 *   lsls r0, r5
 *   adds r0, #8
 *   uxth r0, r0
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08358c10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08358d3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = a2;
    uint32_t r0 = ext_08358c10(a0, a1, a2, a3);
    r4 = r4 + 9;
    r0 = r0 + r4;
    r5 = 3 - r5;
    r0 &= 0xffffu;
    uint32_t sh = r5 & 0xffu;
    r0 = (sh >= 32) ? 0 : (r0 << sh);
    r0 = r0 + 8;
    r0 &= 0xffffu;
    return r0;
}
