/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08296e88 — S605 CM4 image, flash 0x08296E88, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08296e88__08296e88.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_083050c8
 *   ldr r3, [pc, #0xc]
 *   ubfx.w r0, r0, #0, #0x16
 *   orr.w r0, r0, #0x400000
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x14241540  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083050c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08296e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_083050c8(a0, a1, a2, a3);
    uint32_t r3 = 0x14241540u;
    r0 = r0 & 0x3fffffu;
    r0 = r0 | 0x400000u;
    *(uint32_t *)(uintptr_t)r3 = r0;
    return r0;
}
