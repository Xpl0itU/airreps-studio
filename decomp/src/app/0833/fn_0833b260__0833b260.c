/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833b260 — S705 CM4 image, flash 0x0833B260, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833b260__0833b260.c.
 *
 * Original disassembly:
 *   ldr.w r2, [r3, r0, lsl #2]
 *   ldr r3, [r2, #0x20]
 *   ldr r2, [r2, #0x1c]
 *   subs r3, r3, r2
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b260(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + (a0 << 2));
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x20);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x1c);
    r3 = r3 - r2;
    *(uint32_t *)(uintptr_t)a1 = r3;
    return 0;
}
