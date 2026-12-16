/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 26 seeded input cases (102 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fb2e2 — S705 CM4 image, flash 0x081FB2E2, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fb2e2__081fb2e2.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 *   mov r2, r3
 *   .L81fb2e8_081fb2e2:
 *   sxtb r4, r3
 *   cmp r1, r4
 *   bgt .L81fb2f6_081fb2e2
 *   clz.w r0, r2
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 *   .L81fb2f6_081fb2e2:
 *   ldr.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   orrs r2, r4
 *   b .L81fb2e8_081fb2e2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb2e2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = r3;

L81fb2e8_081fb2e2:
    {
        int32_t r4 = (int32_t)(int8_t)(r3 & 0xff);
        if ((int32_t)a1 > r4) {
            goto L81fb2f6_081fb2e2;
        }
        return (r2 == 0) ? 1u : 0u;
    }
L81fb2f6_081fb2e2:
    {
        uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2));
        r3 += 1;
        r2 |= r4;
        goto L81fb2e8_081fb2e2;
    }
}
