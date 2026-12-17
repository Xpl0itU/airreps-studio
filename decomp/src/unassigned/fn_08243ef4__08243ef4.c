/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08243ef4 — S605 CM4 image, flash 0x08243EF4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08243ef4__08243ef4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   add.w r0, r3, r0, lsl #1
 *   ldrb r0, [r0, #1]
 *   bx lr
 *   .word 0x142077de  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08243ef4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142077de;
    uint32_t r0 = r3 + (a0 << 1);
    return *(uint8_t *)(uintptr_t)(r0 + 1);
}
