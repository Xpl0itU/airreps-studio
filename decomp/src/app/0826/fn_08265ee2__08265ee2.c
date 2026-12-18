/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08265ee2 — S605 CM4 image, flash 0x08265EE2, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08265ee2__08265ee2.c.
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
 *   b.w ext_08265294
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08265294(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08265ee2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint32_t saved_r4 = r4;
    uint32_t sp4;
    uint32_t sp8;
    uint32_t spc;
    uint32_t sp10;
    uint32_t r3;
    uint32_t r2 = a3;
    r4 = sp8;
    r3 = spc;
    spc = r4;
    r4 = sp4;
    sp8 = r4;
    r4 = sp10;
    sp4 = r4;
    r4 = saved_r4;
    (void)r4;
    return ext_08265294(a0, a1, r2, r3);
}
