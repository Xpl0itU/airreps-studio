/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 51 seeded input cases (77 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08353ffa — S705 CM4 image, flash 0x08353FFA, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08353ffa__08353ffa.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   adds r2, r1, r0
 *   movs r3, #0
 *   .L8354000_08353ffa:
 *   cmp r1, r2
 *   bne .L835400c_08353ffa
 *   sdiv.w r0, r3, r0
 *   sxtb r0, r0
 *   pop {r4, pc}
 *   .L835400c_08353ffa:
 *   ldrsb.w r4, [r1], #1
 *   add r3, r4
 *   b .L8354000_08353ffa
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08353ffa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r4 = 0;
    a2 = a1 + a0;
    a3 = 0;
L8354000_08353ffa:
    if (a1 == a2) {
        a0 = (uint32_t)((int32_t)a3 / (int32_t)a0);
        a0 = (uint32_t)(int32_t)(int8_t)a0;
        return a0;
    }
    r4 = *(int8_t *)(uintptr_t)a1;
    a1 = a1 + 1;
    a3 = a3 + (uint32_t)r4;
    goto L8354000_08353ffa;
}
