/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356d60 — S705 CM4 image, flash 0x08356D60, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356d60__08356d60.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r2, [r3, #0x1d4]
 *   lsls r2, r2, #0x1d
 *   ittt ne
 *   ldrbne.w r2, [r3, #0x1d4]
 *   andne.w r2, r2, #7
 *   strbne.w r2, [r3, #0x1d4]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356d60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1d4);
    if ((r2 << 0x1d) != 0) {
        r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1d4);
        r2 &= 7;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1d4) = (uint8_t)r2;
    }
    return a0;
}
