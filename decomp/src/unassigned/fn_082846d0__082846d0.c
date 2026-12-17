/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082846d0 — S605 CM4 image, flash 0x082846D0, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082846d0__082846d0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #0
 *   bl ext_081fce10
 *   ldr r0, [pc, #8]
 *   pop {r3, pc}
 *   .word 0x0603a9ca  @ pool +0x10
 *   .word 0x0830b74f  @ pool +0x14
 *   .word 0x03fffff5  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fce10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082846d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = 0x0603a9ca;
    r0 = 0x0830b74f;
    r2 = 0;
    r0 = ext_081fce10(r0, r1, r2, r3);
    r0 = 0x03fffff5;
    return r0;
}
