/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082bb644 — S605 CM4 image, flash 0x082BB644, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082bb644__082bb644.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08305558
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   movs r2, #0
 *   strb.w r2, [r3, #0xc0]
 *   pop {r3, pc}
 *   .word 0x142428c8  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bb644(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08305558(a0, a1, a2, a3);
    uint32_t r3 = 0x142428c8;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc0) = (uint8_t)r2;
    return r0;
}
