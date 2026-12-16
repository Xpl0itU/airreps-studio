/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827e3d4 — S705 CM4 image, flash 0x0827E3D4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827e3d4__0827e3d4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   add.w r0, r3, r0, lsl #2
 *   ldr r0, [r0, #0x34]
 *   bx lr
 *   .word 0x14241218  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827e3d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241218u;
    uint32_t r0;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r0 = r3 + (a0 << 2);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x34);
    (void)a1;
    (void)a2;
    (void)a3;
    return r0;
}
