/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827f548 — S705 CM4 image, flash 0x0827F548, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827f548__0827f548.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldr r3, [r4]
 *   cbnz r3, .L827f556_0827f548
 *   bl ext_081fc600
 *   str r0, [r4]
 *   .L827f556_0827f548:
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_081fc606
 *   .word 0x142413dc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc606(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f548(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142413dc;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r3 != 0) {
        goto L827f556_0827f548;
    }
    *(uint32_t *)(uintptr_t)r4 = ext_081fc600(a0, a1, a2, a3);
L827f556_0827f548: ;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r4;
    return ext_081fc606(r0, a1, a2, a3);
}
