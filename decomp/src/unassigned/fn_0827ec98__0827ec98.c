/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827ec98 — S705 CM4 image, flash 0x0827EC98, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827ec98__0827ec98.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldrb.w r0, [r3, #0x173]
 *   cbnz r0, .L827eca6_0827ec98
 *   b.w ext_0827eb24
 *   .L827eca6_0827ec98:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14241218  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827eb24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827ec98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241218u;
    uint32_t r0;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x173);
    if (r0 != 0) {
        return 0;
    }
    return ext_0827eb24(r0, a1, a2, r3);
}
