/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e4488 — S705 CM4 image, flash 0x081E4488, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e4488__081e4488.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   movs r2, #0x4c
 *   mla.w r0, r0, r2, r3
 *   bl ext_081e303c
 *   ldr r3, [pc, #0xc]
 *   movs r0, #0
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x0428f220  @ pool +0x18
 *   .word 0x0428f26c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e303c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4488(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x0428f220;
    uint32_t r2 = 0x4c;
    uint32_t r0 = a0 * r2 + r3;
    r0 = ext_081e303c(r0, a1, r2, r3);
    r3 = 0x0428f26c;
    r0 = 0;
    *(uint32_t *)(uintptr_t)r3 = r0;
    return r0;
}
