/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08294d28 — S705 CM4 image, flash 0x08294D28, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08294d28__08294d28.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08302488
 *   ldr r3, [pc, #0xc]
 *   ubfx.w r0, r0, #0, #0x16
 *   orr.w r0, r0, #0x400000
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x14241560  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302488(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08302488(a0, a1, a2, a3);
    r0 = r0 & 0x3FFFFF;
    r0 = r0 | 0x400000;
    *(uint32_t *)(uintptr_t)0x14241560 = r0;
    return r0;
}
