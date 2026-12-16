/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ac54c — S705 CM4 image, flash 0x082AC54C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ac54c__082ac54c.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0x54
 *   .L82ac550_082ac54c:
 *   cmp r3, #5
 *   bne .L82ac558_082ac54c
 *   movs r0, #0
 *   bx lr
 *   .L82ac558_082ac54c:
 *   mul.w r1, r2, r3
 *   adds r3, #1
 *   ldrb r1, [r0, r1]
 *   lsls r1, r1, #0x1e
 *   bpl .L82ac550_082ac54c
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ac54c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0;
    uint32_t r2 = 0x54;
L82ac550_082ac54c:
    if (r3 == 5) {
        return 0;
    }
L82ac558_082ac54c:
    {
        uint32_t r1 = r2 * r3;
        r3 = r3 + 1;
        r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r1);
        r1 <<= 30;
        if ((int32_t)r1 >= 0) {
            goto L82ac550_082ac54c;
        }
    }
    return 1;
}
