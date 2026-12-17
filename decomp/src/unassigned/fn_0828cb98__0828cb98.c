/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828cb98 — S605 CM4 image, flash 0x0828CB98, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828cb98__0828cb98.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #8]
 *   cmp r3, #7
 *   bhi .L828cba8_0828cb98
 *   cmp r3, #0x3f
 *   beq .L828cba8_0828cb98
 *   ldrb r0, [r0, r3]
 *   lsrs r0, r0, #2
 *   bx lr
 *   .L828cba8_0828cb98:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828cb98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 8);
    if (r3 > 7) {
        goto L828cba8_0828cb98;
    }
    if (r3 == 0x3f) {
        goto L828cba8_0828cb98;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r3);
    r0 = r0 >> 2;
    return r0;
L828cba8_0828cb98:
    r0 = 0x3f;
    return r0;
}
