/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08294930 — S705 CM4 image, flash 0x08294930, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08294930__08294930.c.
 *
 * Original disassembly:
 *   mov.w r3, #-0x50000000
 *   push {r4, lr}
 *   movs r4, #0
 *   str.w r4, [r3, #0x10c]
 *   bl ext_081fd136
 *   ldr r3, [pc, #4]
 *   str.w r4, [r3, #0x1dc]
 *   pop {r4, pc}
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd136(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xB0000000;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10c) = 0;
    uint32_t r0 = ext_081fd136(a0, a1, a2, r3);
    r3 = 0xb0010000;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1dc) = 0;
    return r0;
}
