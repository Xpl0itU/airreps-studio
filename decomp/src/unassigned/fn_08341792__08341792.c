/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08341792 — S605 CM4 image, flash 0x08341792, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08341792__08341792.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   uxtb r0, r0
 *   bl ext_0833eecc
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833eecc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08341792(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0833eecc(a0 & 0xffu, a1, a2, a3);
}
