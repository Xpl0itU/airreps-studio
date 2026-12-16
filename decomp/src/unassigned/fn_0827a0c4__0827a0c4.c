/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827a0c4 — S705 CM4 image, flash 0x0827A0C4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827a0c4__0827a0c4.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r4, r1
 *   ldr r5, [pc, #0x18]
 *   ldr r1, [r0]
 *   .L827a0cc_0827a0c4:
 *   cbnz r1, .L827a0d0_0827a0c4
 *   pop {r4, r5, r6, pc}
 *   .L827a0d0_0827a0c4:
 *   ldr r6, [r1]
 *   movw.w r3, #0x646
 *   mov r2, r5
 *   mov r0, r4
 *   bl ext_0827e728
 *   mov r1, r6
 *   b .L827a0cc_0827a0c4
 *   .word 0x08324c71  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a0c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r5 = 0x08324c71;
    uint32_t r1 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r0 = a0;
L827a0cc_0827a0c4:
    if (r1 == 0) {
        return r0;
    }
    uint32_t r6 = *(uint32_t *)(uintptr_t)r1;
    r0 = ext_0827e728(r4, r1, r5, 0x646);
    r1 = r6;
    goto L827a0cc_0827a0c4;
}
