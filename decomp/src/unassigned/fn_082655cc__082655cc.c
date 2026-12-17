/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082655cc — S605 CM4 image, flash 0x082655CC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082655cc__082655cc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0xff
 *   str r2, [r3]
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bx lr
 *   .word 0x14240018  @ pool +0x10
 *   .word 0x14240028  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082655cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)0x14240018u = 0xff;
    *(uint8_t *)(uintptr_t)0x14240028u = 1;
    return a0;
}
