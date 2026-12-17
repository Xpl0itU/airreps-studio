/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08251bc4 — S605 CM4 image, flash 0x08251BC4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08251bc4__08251bc4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrb r2, [r3]
 *   b.w ext_08251a88
 *   .word 0x1423ab32  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08251a88(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08251bc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ab32;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    return ext_08251a88(a0, a1, r2, r3);
}
