/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 126 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0834198c — S605 CM4 image, flash 0x0834198C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834198c__0834198c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   bl ext_083627cc
 *   movs r3, #0
 *   mov r2, r0
 *   str r3, [sp]
 *   movs r1, #1
 *   mov r0, r4
 *   bl ext_0836224c
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083627cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836224c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834198c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_083627cc(a0, a1, a2, a3);
    uint32_t r3 = 0;
    uint32_t r2 = r0;
    uint32_t r1 = 1;
    r0 = r4;
    r0 = ext_0836224c(r0, r1, r2, r3);
    return r0;
}
