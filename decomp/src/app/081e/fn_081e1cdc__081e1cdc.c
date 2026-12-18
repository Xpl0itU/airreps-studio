/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e1cdc — S705 CM4 image, flash 0x081E1CDC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e1cdc__081e1cdc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r3]
 *   str.w r2, [r3, #0x100]
 *   movs r2, #0
 *   str.w r2, [r3, #0x104]
 *   str.w r2, [r3, #0x108]
 *   bx lr
 *   .word 0x14206d90  @ pool +0x18
 *   .word 0x30557c33  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e1cdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d90;
    uint32_t r2 = 0x30557c33;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x100) = r2;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x104) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x108) = r2;
    return a0;
}
