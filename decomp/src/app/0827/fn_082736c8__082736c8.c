/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082736c8 — S605 CM4 image, flash 0x082736C8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082736c8__082736c8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   mov r2, r0
 *   ldr.w r0, [r3, #0x170]
 *   b.w ext_082802ca
 *   .word 0x14241014  @ pool +0x10
 *   .word 0x082732c3  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082802ca(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082736c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241014u;
    uint32_t r1 = 0x082732c3u;
    uint32_t r2 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x170);
    return ext_082802ca(r0, r1, r2, a3);
}
