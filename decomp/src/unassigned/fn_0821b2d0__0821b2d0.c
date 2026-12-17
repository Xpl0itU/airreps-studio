/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821b2d0 — S605 CM4 image, flash 0x0821B2D0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821b2d0__0821b2d0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_08305298
 *   cmp r4, #0
 *   ldr r0, [pc, #0x10]
 *   it eq
 *   moveq r0, #0
 *   pop {r4, pc}
 *   .word 0x0607e3d5  @ pool +0x1c
 *   .word 0x083353c8  @ pool +0x20
 *   .word 0x03fffff1  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821b2d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_08305298(0x083353c8u, 0x0607e3d5u, 1u, a0);
    uint32_t r0 = 0x03fffff1u;
    if (r4 == 0) {
        r0 = 0;
    }
    return r0;
}
