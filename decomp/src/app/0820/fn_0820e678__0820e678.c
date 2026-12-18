/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820e678 — S705 CM4 image, flash 0x0820E678, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820e678__0820e678.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_082267c4
 *   ldr r1, [pc, #0x14]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 *   .word 0x060722a5  @ pool +0x1c
 *   .word 0x0833122c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082267c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e678(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3 = a3, r4;
    r0 = ext_082267c4(r0, a1, a2, r3);
    r1 = 0x060722a5;
    r4 = r0;
    r3 = r0;
    r2 = 1;
    r0 = 0x0833122c;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = (r4 == 0) ? 1u : 0u;
    return r0;
}
