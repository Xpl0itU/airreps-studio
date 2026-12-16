/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 60 seeded input cases (68 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081db7dc — S705 CM4 image, flash 0x081DB7DC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db7dc__081db7dc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cbz r2, .L81db7e8_081db7dc
 *   ldrd.w r2, r0, [r3, #0x38]
 *   bx r2
 *   .L81db7e8_081db7dc:
 *   bx lr
 *   .word 0x1420aa44  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1420aa44;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0) {
        return a0;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x38);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x3c);
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r2)(r0, a1, r2, r3);
}
