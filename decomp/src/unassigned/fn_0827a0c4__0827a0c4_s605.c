/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0827a0c4 — S605 CM4 image, flash 0x0827A0C4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827a0c4__0827a0c4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   add.w r1, r0, #9
 *   movs r0, #0
 *   bl ext_0827fec8
 *   adds r0, #9
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fec8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a0c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0827fec8(0, a0 + 9, a2, a3);
    return r0 + 9;
}
