/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e45b0 — S705 CM4 image, flash 0x081E45B0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e45b0__081e45b0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L81e45c8_081e45b0
 *   ldr r3, [r1, #8]
 *   cbz r3, .L81e45c8_081e45b0
 *   ldr r0, [pc, #0x10]
 *   bl ext_081e303c
 *   bl ext_081e459c
 *   mov r0, r4
 *   .L81e45c6_081e45b0:
 *   pop {r4, pc}
 *   .L81e45c8_081e45b0:
 *   movs r0, #2
 *   b .L81e45c6_081e45b0
 *   .word 0x0428f270  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e303c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e459c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e45b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 != 0)
        goto L81e45c8_081e45b0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    if (r3 == 0)
        goto L81e45c8_081e45b0;
    uint32_t r0 = 0x0428f270;
    r0 = ext_081e303c(r0, a1, a2, r3);
    r0 = ext_081e459c(r0, a1, a2, r3);
    r0 = r4;
L81e45c6_081e45b0:
    return r0;
L81e45c8_081e45b0:
    r0 = 2;
    goto L81e45c6_081e45b0;
}
