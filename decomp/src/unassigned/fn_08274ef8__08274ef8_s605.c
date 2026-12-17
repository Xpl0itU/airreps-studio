/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08274ef8 — S605 CM4 image, flash 0x08274EF8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08274ef8__08274ef8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08273694
 *   cbz r0, .L8274f0e_08274ef8
 *   ldrb.w r0, [r0, #0x20]
 *   subs r0, #1
 *   cmp r0, #3
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   .L8274f0e_08274ef8:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273694(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274ef8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08273694(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x20);
        r0 = r0 - 1;
        if (r0 > 3u) {
            r0 = 0;
        } else {
            r0 = 1;
        }
    }
    return r0;
}
