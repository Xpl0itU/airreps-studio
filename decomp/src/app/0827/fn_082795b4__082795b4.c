/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082795b4 — S705 CM4 image, flash 0x082795B4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082795b4__082795b4.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   ldrh.w r4, [r0, #0x40]
 *   ands.w r3, r4, #4
 *   beq .L82795cc_082795b4
 *   bic.w r4, r4, #4
 *   strh.w r4, [r0, #0x40]
 *   pop {r4, r5}
 *   bx lr
 *   .L82795cc_082795b4:
 *   pop {r4, r5}
 *   b.w ext_0827952c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827952c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082795b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x40);
    uint32_t r3 = r4 & 4;
    if (r3 == 0) {
        goto L82795cc_082795b4;
    }
    r4 &= ~4;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x40) = (uint16_t)r4;
    return a0;
L82795cc_082795b4:
    return ext_0827952c(a0, a1, a2, r3);
}
