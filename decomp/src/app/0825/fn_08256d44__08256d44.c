/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08256d44 — S605 CM4 image, flash 0x08256D44, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08256d44__08256d44.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08238ba4
 *   ldr r3, [pc, #4]
 *   strb.w r4, [r3, #0x20]
 *   pop {r4, pc}
 *   .word 0x1423acf4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08238ba4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08256d44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    uint32_t r4;
    r4 = r0;
    r0 = ext_08238ba4(r0, a1, a2, a3);
    r3 = 0x1423acf4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x20) = (uint8_t)r4;
    return r0;
}
