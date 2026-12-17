/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08297138 — S605 CM4 image, flash 0x08297138, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08297138__08297138.c.
 *
 * Original disassembly:
 *   cmp r0, #7
 *   push {r3, lr}
 *   bls .L829714e_08297138
 *   cmp r0, #8
 *   beq .L8297152_08297138
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   mov.w r2, #0x118
 *   bl ext_082661ac
 *   .L829714e_08297138:
 *   ldr r0, [pc, #0x10]
 *   .L8297150_08297138:
 *   pop {r3, pc}
 *   .L8297152_08297138:
 *   ldr r0, [pc, #0x10]
 *   b .L8297150_08297138
 *   .word 0x0832a72f  @ pool +0x20
 *   .word 0x0832a699  @ pool +0x24
 *   .word 0x14208668  @ pool +0x28
 *   .word 0x14208678  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08297138(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 7u) {
        return 0x14208668u;
    }
    if (a0 == 8u) {
        return 0x14208678u;
    }
    (void)ext_082661ac(0x0832a699u, 0x0832a72fu, 0x118u, a3);
    return 0x14208668u;
}
