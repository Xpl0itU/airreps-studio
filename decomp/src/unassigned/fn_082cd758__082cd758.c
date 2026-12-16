/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cd758 — S705 CM4 image, flash 0x082CD758, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cd758__082cd758.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   bl ext_08295098
 *   ldr r0, [pc, #0x10]
 *   bl ext_08295098
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08295098
 *   .word 0x14244674  @ pool +0x18
 *   .word 0x14244668  @ pool +0x1c
 *   .word 0x1424465c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08295098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cd758(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = 0x14244674;
    r0 = ext_08295098(r0, a1, a2, a3);
    r0 = 0x14244668;
    r0 = ext_08295098(r0, a1, a2, a3);
    r0 = 0x1424465c;
    return ext_08295098(r0, a1, a2, a3);
}
