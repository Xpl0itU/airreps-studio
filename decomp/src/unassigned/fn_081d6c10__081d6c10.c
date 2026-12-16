/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d6c10 — S705 CM4 image, flash 0x081D6C10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d6c10__081d6c10.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r2, [r3, #0x10]
 *   str r2, [r0]
 *   ldrb r3, [r3]
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 *   .word 0x040243d4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d6c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x040243d4;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10);
    *(uint32_t *)(uintptr_t)a0 = r2;
    r3 = *(uint8_t *)(uintptr_t)r3;
    *(uint32_t *)(uintptr_t)a1 = r3;
    return 0;
}
