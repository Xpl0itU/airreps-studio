/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d6e64 — S705 CM4 image, flash 0x081D6E64, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d6e64__081d6e64.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3, #0x1a]
 *   ldr r1, [r3, #4]
 *   ldrb.w r3, [r3, #0x24]
 *   ldrb r0, [r1, r2]
 *   cmp r3, #7
 *   beq .L81d6e7a_081d6e64
 *   cmp r0, r3
 *   it lo
 *   movlo r0, r3
 *   .L81d6e7a_081d6e64:
 *   bx lr
 *   .word 0x040243d4  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d6e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x040243d4;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1a);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x24);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2);
    if (r3 != 7) {
        if (r0 < r3) {
            r0 = r3;
        }
    }
    return r0;
}
