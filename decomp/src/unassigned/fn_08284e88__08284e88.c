/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08284e88 — S605 CM4 image, flash 0x08284E88, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08284e88__08284e88.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_081fce10
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_0827827a
 *   .word 0x0603a26f  @ pool +0x1c
 *   .word 0x0830b74f  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fce10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827827a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08284e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r3 = r0;
    r4 = r0;
    r1 = 0x0603a26f;
    r0 = 0x0830b74f;
    r2 = 1;
    r0 = ext_081fce10(r0, r1, r2, r3);
    r0 = r4;
    return ext_0827827a(r0, r1, r2, r3);
}
