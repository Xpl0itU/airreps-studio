/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08269e88 — S605 CM4 image, flash 0x08269E88, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08269e88__08269e88.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   bl ext_081fce10
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3]
 *   pop {r3, pc}
 *   .word 0x06043749  @ pool +0x14
 *   .word 0x0830b741  @ pool +0x18
 *   .word 0x14240efc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fce10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08269e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    r2 = 0;
    r1 = 0x06043749u;
    r0 = 0x0830b741u;
    r0 = ext_081fce10(r0, r1, r2, a3);
    r3 = 0x14240efcu;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    return r0;
}
