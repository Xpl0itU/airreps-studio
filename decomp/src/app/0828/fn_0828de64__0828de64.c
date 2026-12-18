/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828de64 — S705 CM4 image, flash 0x0828DE64, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828de64__0828de64.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   ldr r2, [r3, #4]
 *   b.w ext_0828dce8
 *   .word 0x14208b30  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828dce8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828de64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14208b30;
    uint32_t r2;
    (void)a2;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    return ext_0828dce8(a0, a1, r2, r3);
}
