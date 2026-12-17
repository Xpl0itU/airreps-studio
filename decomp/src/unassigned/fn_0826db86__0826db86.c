/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0826db86 — S605 CM4 image, flash 0x0826DB86, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826db86__0826db86.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   bl ext_0826db04
 *   cbz r0, .L826db92_0826db86
 *   ldrh r0, [r0, #2]
 *   .L826db92_0826db86:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826db04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826db86(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    (void)a2;
    r0 = ext_0826db04(a0, a1, 1, a3);
    if (r0 == 0) {
        goto L826db92_0826db86;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 2);
L826db92_0826db86:
    return r0;
}
