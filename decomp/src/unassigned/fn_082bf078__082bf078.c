/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082bf078 — S705 CM4 image, flash 0x082BF078, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082bf078__082bf078.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3, #8]
 *   movs r0, #2
 *   cmp r2, #1
 *   itt eq
 *   strbeq r0, [r3, #8]
 *   moveq r0, #0
 *   bx lr
 *   .word 0x142429e4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082bf078(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142429e4;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r0 = 2;

    if (r2 == 1) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r0;
        r0 = 0;
    }
    return r0;
}
