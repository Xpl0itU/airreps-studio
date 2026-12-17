/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0829566c — S605 CM4 image, flash 0x0829566C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0829566c__0829566c.c.
 *
 * Original disassembly:
 *   subs r3, r1, #1
 *   rsbs r1, r3, #0
 *   adcs r1, r3
 *   push {r4, lr}
 *   bl ext_081fd316
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   bl ext_081fcde4
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x0605061c  @ pool +0x20
 *   .word 0x0830b7dd  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcde4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd316(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829566c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 - 1;
    uint32_t r1 = 0u - r3;
    uint32_t carry = (r3 == 0) ? 1u : 0u;
    r1 = r1 + r3 + carry;
    uint32_t r4 = ext_081fd316(a0, r1, a2, a3);
    ext_081fcde4(0x0830b7dd, 0x0605061c, 1, r4);
    return r4;
}
