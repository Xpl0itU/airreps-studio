/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08280328 — S605 CM4 image, flash 0x08280328, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08280328__08280328.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8280338_08280328
 *   ldrb r0, [r3, #4]
 *   ldrb r3, [r1]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L8280338_08280328:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08280328(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    if (r3 == 0) {
        goto L8280338_08280328;
    }
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1);
    r3 = r0 - r3;
    r0 = 0u - r3;
    uint32_t c = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
L8280338_08280328:
    return 1;
}
