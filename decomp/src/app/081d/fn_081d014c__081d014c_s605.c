/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d014c — S605 CM4 image, flash 0x081D014C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d014c__081d014c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #1
 *   strb r2, [r3]
 *   add.w r0, r1, #0x38
 *   movs r2, #0x52
 *   b.w ext_082661f8
 *   .word 0x142095d8  @ pool +0x14
 *   .word 0x060032ee  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d014c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142095d8u;
    uint32_t r1 = 0x060032eeu;
    *(uint8_t *)(uintptr_t)r3 = 1;
    uint32_t r0 = r1 + 0x38;
    uint32_t r2 = 0x52;
    return ext_082661f8(r0, r1, r2, r3);
}
