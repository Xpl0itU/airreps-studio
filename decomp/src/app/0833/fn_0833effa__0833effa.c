/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833effa — S605 CM4 image, flash 0x0833EFFA, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833effa__0833effa.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r5, r0
 *   mov r4, r1
 *   mov r6, r2
 *   orrs r4, r6
 *   bl ext_0833efe4
 *   movw.w r3, #0x301
 *   str r4, [r5, #8]
 *   str r3, [r5]
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833efe4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833effa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r4 = a1;
    uint32_t r6 = a2;
    r4 = r4 | r6;
    uint32_t r0 = ext_0833efe4(a0, a1, a2, a3);
    uint32_t r3 = 0x301;
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 8) = r4;
    *(uint32_t *)(uintptr_t)r5 = r3;
    return r0;
}
