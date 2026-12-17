/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 64 seeded input cases (64 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e6e8a — S605 CM4 image, flash 0x082E6E8A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e6e8a__082e6e8a.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   .L82e6e8e_082e6e8a:
 *   cmp r3, r2
 *   blt .L82e6e94_082e6e8a
 *   pop {r4, pc}
 *   .L82e6e94_082e6e8a:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L82e6e8e_082e6e8a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e6e8a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0;
    uint32_t r4;
    (void)a3;
L82e6e8e_082e6e8a:
    if ((int32_t)r3 >= (int32_t)r2)
        return r0;
L82e6e94_082e6e8a:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + r3 * 4u);
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + r3 * 4u) = r4;
    r3 += 1u;
    goto L82e6e8e_082e6e8a;
}
