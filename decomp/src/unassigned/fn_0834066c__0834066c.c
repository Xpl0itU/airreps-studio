/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0834066c — S705 CM4 image, flash 0x0834066C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0834066c__0834066c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08340194
 *   cbz r0, .L8340678_0834066c
 *   movs r3, #6
 *   strb r3, [r0, #4]
 *   .L8340678_0834066c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08340194(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834066c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08340194(a0, a1, a2, a3);
    if (r0 != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = 6;
    }
    return r0;
}
