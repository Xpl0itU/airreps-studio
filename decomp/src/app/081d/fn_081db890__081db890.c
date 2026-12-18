/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081db890 — S705 CM4 image, flash 0x081DB890, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db890__081db890.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #4]
 *   cbnz r0, .L81db8a2_081db890
 *   bic.w r3, r3, #7
 *   .L81db89c_081db890:
 *   orrs r1, r3
 *   str r1, [r2, #4]
 *   bx lr
 *   .L81db8a2_081db890:
 *   bic.w r3, r3, #0x70
 *   b .L81db89c_081db890
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db890(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    if (a0 == 0) {
        r3 = r3 & ~7;
    } else {
        r3 = r3 & ~0x70;
    }
    a1 = a1 | r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = a1;
    return a0;
}
