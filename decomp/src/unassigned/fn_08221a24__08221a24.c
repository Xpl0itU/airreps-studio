/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08221a24 — S705 CM4 image, flash 0x08221A24, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08221a24__08221a24.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r0, [r3, #0x1c]
 *   adds r2, r3, #6
 *   cmp r0, #0x20
 *   ite eq
 *   moveq r0, r2
 *   movne r0, r3
 *   bx lr
 *   .word 0x14234bd2  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08221a24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14234bd2;
    uint32_t r0 = *(uint8_t *)(uintptr_t)(r3 + 0x1c);
    uint32_t r2 = r3 + 6;
    if (r0 == 0x20) {
        r0 = r2;
    } else {
        r0 = r3;
    }
    return r0;
}
