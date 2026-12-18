/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08236944 — S605 CM4 image, flash 0x08236944, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08236944__08236944.c.
 *
 * Original disassembly:
 *   ldr.w r3, [r0, #0xc4]
 *   cmp r3, #0xc
 *   itte ls
 *   ldrls r2, [pc, #8]
 *   ldrls.w r0, [r2, r3, lsl #2]
 *   movwhi.w r0, #0xbb80
 *   bx lr
 *   .word 0x1420744c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08236944(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc4);
    uint32_t r0;

    if (r3 <= 0xc) {
        uint32_t r2 = 0x1420744c;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + ((uintptr_t)r3 << 2));
    } else {
        r0 = 0xbb80;
    }
    return r0;
}
