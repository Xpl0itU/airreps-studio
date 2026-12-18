/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e45f0 — S605 CM4 image, flash 0x081E45F0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e45f0__081e45f0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L81e4608_081e45f0
 *   ldr r3, [r1, #8]
 *   cbz r3, .L81e4608_081e45f0
 *   ldr r0, [pc, #0x10]
 *   bl ext_081e307c
 *   bl ext_081e45dc
 *   mov r0, r4
 *   .L81e4606_081e45f0:
 *   pop {r4, pc}
 *   .L81e4608_081e45f0:
 *   movs r0, #2
 *   b .L81e4606_081e45f0
 *   .word 0x0428f270  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e307c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e45dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e45f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;

    r4 = r0;
    if (r0 != 0) goto L81e4608_081e45f0;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 8);
    if (r3 == 0) goto L81e4608_081e45f0;
    r0 = 0x0428f270;
    r0 = ext_081e307c(r0, r1, r2, r3);
    r0 = ext_081e45dc(r0, r1, r2, r3);
    r0 = r4;
L81e4606_081e45f0:
    return r0;
L81e4608_081e45f0:
    r0 = 2;
    goto L81e4606_081e45f0;
}
