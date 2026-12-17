/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 57 seeded input cases (71 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e6ea0 — S605 CM4 image, flash 0x082E6EA0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e6ea0__082e6ea0.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   .L82e6ea4_082e6ea0:
 *   cmp r3, r2
 *   blt .L82e6eaa_082e6ea0
 *   pop {r4, pc}
 *   .L82e6eaa_082e6ea0:
 *   ldrsh.w r4, [r1, r3, lsl #1]
 *   strh.w r4, [r0, r3, lsl #1]
 *   adds r3, #1
 *   b .L82e6ea4_082e6ea0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e6ea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0;
    int32_t r4;
    (void)a3;
L82e6ea4_082e6ea0:
    if ((int32_t)r3 >= (int32_t)r2)
        return r0;
L82e6eaa_082e6ea0:
    r4 = *(int16_t *)((uint8_t *)(uintptr_t)r1 + r3 * 2u);
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r3 * 2u) = (uint16_t)r4;
    r3 += 1u;
    goto L82e6ea4_082e6ea0;
}
