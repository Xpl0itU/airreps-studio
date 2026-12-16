/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081de814 — S705 CM4 image, flash 0x081DE814, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081de814__081de814.c.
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
 *   b.w ext_081de110
 *   .word 0xa2080000  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de110(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de814(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    if (a0 == 1) {
        r1 = a1 & 0x1fff;
        r1 |= 0x2000;
    } else {
        r1 = a1 << 3;
        r1 &= 0x1fff;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)0xa2080000 + 0x70) = r1;
    return ext_081de110(a0, r1, a2, 0xa2080000);
}
