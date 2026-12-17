/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08284eac — S605 CM4 image, flash 0x08284EAC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08284eac__08284eac.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #3
 *   bl ext_08278818
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   bl ext_081fcde4
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x0603aecb  @ pool +0x1c
 *   .word 0x0830b74f  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcde4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08278818(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08284eac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r1 = 3;
    r0 = ext_08278818(r0, r1, r2, r3);
    r1 = 0x0603aecb;
    r4 = r0;
    r3 = r0;
    r2 = 1;
    r0 = 0x0830b74f;
    r0 = ext_081fcde4(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
