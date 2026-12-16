/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08259424 — S705 CM4 image, flash 0x08259424, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08259424__08259424.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082215e0
 *   cbz r0, .L825942e_08259424
 *   ldrb r0, [r0]
 *   .L825942e_08259424:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082215e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08259424(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082215e0(a0, a1, a2, a3);
    if (r0 != 0) r0 = *(uint8_t *)(uintptr_t)r0;
    return r0;
}
