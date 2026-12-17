/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082dbfcc — S605 CM4 image, flash 0x082DBFCC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082dbfcc__082dbfcc.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   movs r3, #0
 *   str r3, [r2]
 *   ldr r2, [pc, #0xc]
 *   str r3, [r2]
 *   ldr r2, [pc, #0xc]
 *   str r3, [r2]
 *   bx lr
 *   .word 0x14245af4  @ pool +0x10
 *   .word 0x14245af0  @ pool +0x14
 *   .word 0x14245aec  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082dbfcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3 = 0;
    r2 = 0x14245af4u;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r2 = 0x14245af0u;
    *(uint32_t *)(uintptr_t)r2 = r3;
    r2 = 0x14245aecu;
    *(uint32_t *)(uintptr_t)r2 = r3;
    return a0;
}
