/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08263c40 — S605 CM4 image, flash 0x08263C40, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08263c40__08263c40.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x14]
 *   bl ext_082002b8
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08305298
 *   .word 0x08263ac5  @ pool +0x18
 *   .word 0x060c2bf8  @ pool +0x1c
 *   .word 0x0833533c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082002b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08263c40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = 0x08263ac5u;
    r0 = ext_082002b8(r0, r1, r2, r3);
    r3 = r0;
    r1 = 0x060c2bf8u;
    r0 = 0x0833533cu;
    r2 = 1;
    return ext_08305298(r0, r1, r2, r3);
}
