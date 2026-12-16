/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 63 seeded input cases (65 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 63 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08258fa4 — S705 CM4 image, flash 0x08258FA4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08258fa4__08258fa4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   ldr r3, [r3, #0x18]
 *   cbz r3, .L8258fae_08258fa4
 *   bx r3
 *   .L8258fae_08258fa4:
 *   bx lr
 *   .word 0x1423ae24  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08258fa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = *(uint32_t *)(uintptr_t)0x1423ae24;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    if (r3 == 0) return a0;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, a1, a2, a3);
}
