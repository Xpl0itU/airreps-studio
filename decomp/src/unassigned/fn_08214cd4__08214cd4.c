/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08214cd4 — S605 CM4 image, flash 0x08214CD4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08214cd4__08214cd4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0820f484
 *   ldr r4, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   cmp r0, #0
 *   it ne
 *   movne r4, #0
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08305298
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x03fffff1  @ pool +0x20
 *   .word 0x06077ac6  @ pool +0x24
 *   .word 0x083353c8  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820f484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08214cd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0820f484(a0, a1, a2, a3);
    uint32_t r4 = 0x03fffff1u;
    uint32_t r1 = 0x06077ac6u;
    if (r0 != 0) {
        r4 = 0;
    }
    r0 = 0x083353c8u;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08305298(r0, r1, r2, r3);
    return r4;
}
