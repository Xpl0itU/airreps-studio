/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dbb38 — S605 CM4 image, flash 0x081DBB38, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dbb38__081dbb38.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081dbb20
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   ldr.w r0, [r3, #0x84]
 *   sbfx.w r0, r0, #0x10, #7
 *   pop {r3, pc}
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dbb20(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dbb38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081dbb20(a0, a1, a2, a3);
    uint32_t r3 = 0x14206d88U;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x84);
    r0 = (uint32_t)((int32_t)(r0 << 9) >> 25);
    return r0;
}
