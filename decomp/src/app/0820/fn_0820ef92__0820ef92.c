/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0820ef92 — S605 CM4 image, flash 0x0820EF92, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820ef92__0820ef92.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   str r0, [sp, #4]
 *   bl ext_083056a8
 *   ldr r2, [sp, #4]
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_0820ef8e
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820ef8e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820ef92(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t sp4 = r0;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = sp4;
    r1 = 0;
    uint32_t r4 = r0;
    r0 = ext_0820ef8e(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
