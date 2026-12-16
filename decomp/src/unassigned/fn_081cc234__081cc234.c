/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081cc234 — S705 CM4 image, flash 0x081CC234, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cc234__081cc234.c.
 *
 * Original disassembly:
 *   movs r3, #3
 *   strb r3, [r0, #0xd]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = 3u;
    return a0;
}
