/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08279260 — S705 CM4 image, flash 0x08279260, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08279260__08279260.c.
 *
 * Original disassembly:
 *   ubfx.w r0, r0, #0, #0x17
 *   push {r3, lr}
 *   orr.w r0, r0, #0x5c800000
 *   bl ext_0827ef10
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ef10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08279260(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (a0 & 0x7fffff) | 0x5c800000;
    r0 = ext_0827ef10(r0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
