/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 21 seeded input cases (107 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823bd80 — S705 CM4 image, flash 0x0823BD80, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823bd80__0823bd80.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   cbz r1, .L823bd8c_0823bd80
 *   ldr r3, [pc, #8]
 *   movs r1, #0
 *   ldr r3, [r3]
 *   bx r3
 *   .L823bd8c_0823bd80:
 *   bx lr
 *   .word 0x14207650  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823bd80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    r2 = a1;
    if (a1 == 0) {
        goto L823bd8c_0823bd80;
    }
    r3 = *(uint32_t *)(uintptr_t)0x14207650;
    r1 = 0;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, r1, r2, r3);
L823bd8c_0823bd80:
    return a0;
}
