/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0828c09c — S605 CM4 image, flash 0x0828C09C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828c09c__0828c09c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   adds r0, #0x60
 *   bl ext_082784e4
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082784e4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828c09c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 + 0x60;
    return ext_082784e4(r0, a1, a2, a3);
}
