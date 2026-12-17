/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082cf8b8 — S605 CM4 image, flash 0x082CF8B8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082cf8b8__082cf8b8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   bl ext_082971f8
 *   ldr r0, [pc, #0x10]
 *   bl ext_082971f8
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_082971f8
 *   .word 0x14244654  @ pool +0x18
 *   .word 0x14244648  @ pool +0x1c
 *   .word 0x1424463c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082971f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf8b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 0x14244654;
    (void)ext_082971f8(a0, a1, a2, a3);
    a0 = 0x14244648;
    (void)ext_082971f8(a0, a1, a2, a3);
    a0 = 0x1424463c;
    return ext_082971f8(a0, a1, a2, a3);
}
