/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081ed090 — S605 CM4 image, flash 0x081ED090, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ed090__081ed090.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #7
 *   bl ext_0823e070
 *   uxtb r0, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823e070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed090(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0823e070(7, a1, a2, a3);

    return r0 & 0xffu;
}
