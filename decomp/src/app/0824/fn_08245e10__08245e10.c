/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08245e10 — S605 CM4 image, flash 0x08245E10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08245e10__08245e10.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08245df0
 *   eor.w r0, r0, #1
 *   uxtb r0, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08245df0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08245e10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    r0 = ext_08245df0(a0, a1, a2, a3);
    r0 = r0 ^ 1u;
    r0 = r0 & 0xffu;
    return r0;
}
