/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d124a — S705 CM4 image, flash 0x081D124A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d124a__081d124a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   movw.w r1, #0xffff
 *   mov.w r0, #0x608
 *   bl ext_081d11ec
 *   ubfx.w r0, r0, #1, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d124a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d11ec(0x608, 0xffff, 0, a3);
    return (r0 >> 1) & 1;
}
