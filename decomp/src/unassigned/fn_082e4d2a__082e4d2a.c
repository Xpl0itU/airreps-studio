/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 59 seeded input cases (69 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e4d2a — S705 CM4 image, flash 0x082E4D2A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e4d2a__082e4d2a.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   .L82e4d2e_082e4d2a:
 *   cmp r3, r2
 *   blt .L82e4d34_082e4d2a
 *   pop {r4, pc}
 *   .L82e4d34_082e4d2a:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L82e4d2e_082e4d2a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e4d2a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
L82e4d2e_082e4d2a:
    if ((int32_t)r3 < (int32_t)a2) {
        uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
        r3 += 1;
        goto L82e4d2e_082e4d2a;
    }
    return a0;
}
