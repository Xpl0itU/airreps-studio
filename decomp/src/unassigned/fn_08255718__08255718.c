/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08255718 — S605 CM4 image, flash 0x08255718, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255718__08255718.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #8]
 *   ldrh r3, [r0, #4]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   bx lr
 *   .word 0x1423ab6c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08255718(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x1423ab6c;
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r3 == 0) {
        r0 = 0;
    }
    return r0;
}
