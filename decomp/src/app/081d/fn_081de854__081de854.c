/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081de854 — S605 CM4 image, flash 0x081DE854, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081de854__081de854.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   ite eq
 *   ubfxeq.w r1, r1, #0, #0xd
 *   lslne r1, r1, #3
 *   ldr r3, [pc, #0x10]
 *   ite eq
 *   orreq.w r1, r1, #0x2000
 *   ubfxne.w r1, r1, #0, #0xd
 *   str r1, [r3, #0x70]
 *   b.w ext_081de150
 *   .word 0xa2080000  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de854(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r3;

    if (a0 == 1u) {
        r1 = (a1 & 0x1fffu) | 0x2000u;
    } else {
        r1 = (a1 << 3) & 0x1fffu;
    }
    r3 = 0xa2080000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x70) = r1;
    return ext_081de150(a0, r1, a2, r3);
}
