/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08231944 — S705 CM4 image, flash 0x08231944, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08231944__08231944.c.
 *
 * Original disassembly:
 *   subs r2, r0, #1
 *   .L8231946_08231944:
 *   ldrb.w r3, [r2, #1]!
 *   cbnz r3, .L8231950_08231944
 *   strb r3, [r0]
 *   bx lr
 *   .L8231950_08231944:
 *   cmp r3, r1
 *   it ne
 *   strbne.w r3, [r0], #1
 *   b .L8231946_08231944
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08231944(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - 1;
L8231946_08231944:
    r2 += 1;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    if (r3 != 0)
        goto L8231950_08231944;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0) = (uint8_t)r3;
    return a0;
L8231950_08231944:
    if (r3 != a1) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0) = (uint8_t)r3;
        a0 += 1;
    }
    goto L8231946_08231944;
}
