/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827c224 — S605 CM4 image, flash 0x0827C224, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827c224__0827c224.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r4, r1
 *   ldr r5, [pc, #0x18]
 *   ldr r1, [r0]
 *   .L827c22c_0827c224:
 *   cbnz r1, .L827c230_0827c224
 *   pop {r4, r5, r6, pc}
 *   .L827c230_0827c224:
 *   ldr r6, [r1]
 *   movw.w r3, #0x646
 *   mov r2, r5
 *   mov r0, r4
 *   bl ext_08280888
 *   mov r1, r6
 *   b .L827c22c_0827c224
 *   .word 0x08328b8d  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280888(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827c224(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r5 = 0x08328b8du;
    uint32_t r6;
    uint32_t r1 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r0 = a0;
    uint32_t r3;

    for (;;) {
        if (r1 == 0) {
            return r0;
        }
        r6 = *(uint32_t *)(uintptr_t)r1;
        r3 = 0x646u;
        r0 = ext_08280888(r4, r1, r5, r3);
        r1 = r6;
    }
}
