/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ab820 — S705 CM4 image, flash 0x082AB820, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ab820__082ab820.c.
 *
 * Original disassembly:
 *   ldrb r3, [r1]
 *   cmp r3, #1
 *   bne .L82ab832_082ab820
 *   ldr r2, [pc, #0xc]
 *   lsl.w r0, r3, r0
 *   ldr r3, [r2, #4]
 *   orrs r3, r0
 *   str r3, [r2, #4]
 *   .L82ab832_082ab820:
 *   bx lr
 *   .word 0x14241f20  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ab820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint8_t *)(uintptr_t)a1;
    if (r3 == 1) {
        uint32_t r2 = 0x14241f20;
        r0 = r3 << r0;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
        r3 = r3 | r0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r3;
    }
    return r0;
}
