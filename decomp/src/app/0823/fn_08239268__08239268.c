/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08239268 — S705 CM4 image, flash 0x08239268, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08239268__08239268.c.
 *
 * Original disassembly:
 *   cbz r0, .L8239276_08239268
 *   movs r3, #0
 *   strb.w r3, [r0, #0x34]
 *   str r3, [r0, #0x3c]
 *   mov r0, r3
 *   bx lr
 *   .L8239276_08239268:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239268(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0u)
        return 0xffffffffu;
    uint32_t r3 = 0u;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x34) = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x3c) = r3;
    return 0u;
}
