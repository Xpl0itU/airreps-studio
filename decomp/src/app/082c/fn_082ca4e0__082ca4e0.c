/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ca4e0 — S605 CM4 image, flash 0x082CA4E0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ca4e0__082ca4e0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   str r3, [r0, #0xc]
 *   movs r3, #0
 *   strd.w r3, r3, [r0]
 *   strb r3, [r0, #8]
 *   bx lr
 *   .word 0x082ca3e9  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ca4e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x082ca3e9u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    r3 = 0;
    *(uint32_t *)(uintptr_t)a0 = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint8_t)r3;
    return a0;
}
