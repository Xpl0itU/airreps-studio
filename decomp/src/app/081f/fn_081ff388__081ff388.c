/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081ff388 — S605 CM4 image, flash 0x081FF388, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ff388__081ff388.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #0
 *   bl ext_081feaf0
 *   cbz r0, .L81ff398_081ff388
 *   ldrb r0, [r0, #0xe]
 *   .L81ff396_081ff388:
 *   pop {r3, pc}
 *   .L81ff398_081ff388:
 *   movs r0, #1
 *   b .L81ff396_081ff388
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081feaf0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ff388(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 0;
    r0 = ext_081feaf0(r0, r1, a2, a3);
    if (r0 == 0) {
        return 1;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
}
