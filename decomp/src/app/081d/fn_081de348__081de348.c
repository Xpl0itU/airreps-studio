/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081de348 — S605 CM4 image, flash 0x081DE348, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081de348__081de348.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   movw.w r3, #0x586a
 *   str r3, [r4, #0x68]
 *   bl ext_081de150
 *   movw.w r3, #0x9136
 *   str r3, [r4, #0x68]
 *   pop.w {r4, lr}
 *   b.w ext_081de150
 *   .word 0xa2080000  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de348(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0xa2080000u;
    uint32_t r3 = 0x586au;
    uint32_t r0;

    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x68) = r3;
    r0 = ext_081de150(a0, a1, a2, r3);
    r3 = 0x9136u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x68) = r3;
    return ext_081de150(r0, a1, a2, r3);
}
