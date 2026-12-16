/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08277f64 — S705 CM4 image, flash 0x08277F64, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08277f64__08277f64.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   add.w r1, r0, #9
 *   movs r0, #0
 *   bl ext_0827dd68
 *   adds r0, #9
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827dd68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08277f64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 + 9;
    uint32_t r0 = ext_0827dd68(0, r1, a2, a3);
    return r0 + 9;
}
