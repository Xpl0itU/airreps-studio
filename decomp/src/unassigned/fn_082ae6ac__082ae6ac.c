/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ae6ac — S605 CM4 image, flash 0x082AE6AC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ae6ac__082ae6ac.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #0x54
 *   .L82ae6b0_082ae6ac:
 *   cmp r3, #5
 *   bne .L82ae6b8_082ae6ac
 *   movs r0, #0
 *   bx lr
 *   .L82ae6b8_082ae6ac:
 *   mul.w r1, r2, r3
 *   adds r3, #1
 *   ldrb r1, [r0, r1]
 *   lsls r1, r1, #0x1e
 *   bpl .L82ae6b0_082ae6ac
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ae6ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0x54;
L82ae6b0_082ae6ac:
    if (r3 == 5)
        return 0;
    {
        uint32_t r1 = r2 * r3;
        r3 = r3 + 1;
        r1 = *(uint8_t *)((uintptr_t)a0 + r1);
        r1 = r1 << 0x1e;
        if ((int32_t)r1 < 0)
            return 1;
    }
    goto L82ae6b0_082ae6ac;
}
