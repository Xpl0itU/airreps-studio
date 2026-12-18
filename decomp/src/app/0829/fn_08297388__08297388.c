/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08297388 — S605 CM4 image, flash 0x08297388, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08297388__08297388.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fdcb6
 *   ldr r3, [pc, #8]
 *   str.w r0, [r3, #0x670]
 *   pop {r3, pc}
 *   .word 0xb0010000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdcb6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08297388(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fdcb6(a0, a1, a2, a3);
    uint32_t r3 = 0xb0010000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x670) = r0;
    return r0;
}
