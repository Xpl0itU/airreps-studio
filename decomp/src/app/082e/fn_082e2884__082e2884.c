/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e2884 — S705 CM4 image, flash 0x082E2884, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e2884__082e2884.c.
 *
 * Original disassembly:
 *   ldrb r2, [r0, #8]
 *   ldrh r3, [r0, #6]
 *   cmp r2, #0x87
 *   bne .L82e289a_082e2884
 *   sub.w r0, r3, #8
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .L82e289a_082e2884:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2884(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
    if (r2 != 0x87) {
        return 0;
    }
    uint32_t r0 = r3 - 8;
    if (r0 > 1) {
        return 0;
    }
    return 1;
}
