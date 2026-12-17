/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 56 seeded input cases (72 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08357c46 — S605 CM4 image, flash 0x08357C46, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08357c46__08357c46.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   adds r2, r1, r0
 *   movs r3, #0
 *   .L8357c4c_08357c46:
 *   cmp r1, r2
 *   bne .L8357c58_08357c46
 *   sdiv.w r0, r3, r0
 *   sxtb r0, r0
 *   pop {r4, pc}
 *   .L8357c58_08357c46:
 *   ldrsb.w r4, [r1], #1
 *   add r3, r4
 *   b .L8357c4c_08357c46
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08357c46(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 + a0;
    uint32_t r3 = 0;
    uint32_t r1 = a1;
    uint32_t r0 = a0;
    uint32_t r4;

L8357c4c_08357c46:;
    if (r1 == r2) {
        r0 = (uint32_t)((int32_t)r3 / (int32_t)r0);
        r0 = (uint32_t)(int32_t)(int8_t)r0;
        return r0;
    }
L8357c58_08357c46:;
    r4 = (uint32_t)(int32_t)*(int8_t *)(uintptr_t)r1;
    r1 = r1 + 1;
    r3 = r3 + r4;
    goto L8357c4c_08357c46;
}
