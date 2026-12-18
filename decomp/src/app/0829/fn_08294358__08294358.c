/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08294358 — S705 CM4 image, flash 0x08294358, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08294358__08294358.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082e272c
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e272c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082e272c(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
