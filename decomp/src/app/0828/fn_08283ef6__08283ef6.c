/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08283ef6 — S705 CM4 image, flash 0x08283EF6, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08283ef6__08283ef6.c.
 *
 * Original disassembly:
 *   cbz r0, .L8283f00_08283ef6
 *   movs r3, #0
 *   strh r3, [r0, #0xc]
 *   strh r3, [r0, #0x10]
 *   strb r3, [r0, #0x1c]
 *   .L8283f00_08283ef6:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08283ef6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 == 0)
        goto L8283f00_08283ef6;
    r3 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1c) = (uint8_t)r3;
L8283f00_08283ef6:
    return a0;
}
