/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e6284 — S605 CM4 image, flash 0x081E6284, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e6284__081e6284.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   movs r2, #0
 *   str r2, [r3]
 *   bx lr
 *   .word 0x142301bc  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e6284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3;
    r3 = 0x142301bcu;
    r2 = 0u;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return a0;
}
