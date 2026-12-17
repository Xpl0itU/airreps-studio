/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082c11d8 — S605 CM4 image, flash 0x082C11D8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082c11d8__082c11d8.c.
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
 *   .word 0x142429c4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c11d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142429c4u;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r0 = 2;
    if (r2 == 1) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r0;
        r0 = 0;
    }
    return r0;
}
