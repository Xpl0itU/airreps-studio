/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08263d82 — S705 CM4 image, flash 0x08263D82, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08263d82__08263d82.c.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r2, r3
 *   ldrd.w r4, r3, [sp, #8]
 *   str r4, [sp, #0xc]
 *   ldr r4, [sp, #4]
 *   str r4, [sp, #8]
 *   ldr r4, [sp, #0x10]
 *   str r4, [sp, #4]
 *   ldr.w r4, [sp], #4
 *   b.w ext_08263134
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08263134(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08263d82(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t st[4] = { 0, 0, 0, 0 };
    uint32_t r4;
    uint32_t r3;
    uint32_t r2 = a3;
    r4 = st[1];
    r3 = st[2];
    st[2] = r4;
    r4 = st[0];
    st[1] = r4;
    r4 = st[3];
    st[0] = r4;
    return ext_08263134(a0, a1, r2, r3);
}
