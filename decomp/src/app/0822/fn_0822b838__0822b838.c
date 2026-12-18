/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0822b838 — S605 CM4 image, flash 0x0822B838, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822b838__0822b838.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   ldrb r3, [r3]
 *   cmp r3, #0
 *   it ne
 *   movne r0, #0
 *   bx lr
 *   .word 0x14235633  @ pool +0x10
 *   .word 0x00017700  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0822b838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14235633u;
    uint32_t r0 = 0x00017700u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    if (r3 != 0) {
        r0 = 0;
    }
    return r0;
}
