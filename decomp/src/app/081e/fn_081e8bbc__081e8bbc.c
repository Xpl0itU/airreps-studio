/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e8bbc — S605 CM4 image, flash 0x081E8BBC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e8bbc__081e8bbc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r2, #0x1c
 *   mla.w r0, r2, r0, r3
 *   ldr r3, [r0, #8]
 *   ldr r0, [r0, #4]
 *   add r1, r3
 *   cmp r1, r0
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .word 0x142301c0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8bbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r3 = 0x142301c0u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r2 = 0x1c;
    r0 = r2 * r0 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r1 = r1 + r3;
    if (r1 > r0) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
}
