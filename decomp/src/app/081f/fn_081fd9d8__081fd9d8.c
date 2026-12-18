/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 62 seeded input cases (66 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd9d8 — S705 CM4 image, flash 0x081FD9D8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd9d8__081fd9d8.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldrb.w r3, [r2, #0x70]
 *   cbz r3, .L81fd9e4_081fd9d8
 *   ldr r3, [r2, #0x74]
 *   bx r3
 *   .L81fd9e4_081fd9d8:
 *   mov r0, r3
 *   bx lr
 *   .word 0x1423219c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1423219cu;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x70);
    if (r3 == 0) {
        return 0;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74);
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, a1, r2, r3);
}
