/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08232570 — S605 CM4 image, flash 0x08232570, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08232570__08232570.c.
 *
 * Original disassembly:
 *   subs r2, r0, #1
 *   .L8232572_08232570:
 *   ldrb.w r3, [r2, #1]!
 *   cbnz r3, .L823257c_08232570
 *   strb r3, [r0]
 *   bx lr
 *   .L823257c_08232570:
 *   cmp r3, r1
 *   it ne
 *   strbne.w r3, [r0], #1
 *   b .L8232572_08232570
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08232570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a0 - 1u;
    uint32_t r3;

L8232572_08232570:
    r2 += 1u;
    r3 = *(uint8_t *)(uintptr_t)r2;
    if (r3 != 0) {
        goto L823257c_08232570;
    }
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    return r0;

L823257c_08232570:
    if (r3 != r1) {
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
        r0 += 1u;
    }
    goto L8232572_08232570;
}
