/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cc4dc — S705 CM4 image, flash 0x082CC4DC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cc4dc__082cc4dc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   ldrb r0, [r3, #1]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   bx lr
 *   .word 0x14244654  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cc4dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14244654u;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t v = (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    uint32_t c = 0;
    for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
        c++;
    }
    return c >> 5;
}
