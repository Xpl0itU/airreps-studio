/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081fd2a0 — S705 CM4 image, flash 0x081FD2A0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd2a0__081fd2a0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081ce4f4
 *   subs r3, r0, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce4f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd2a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081ce4f4(a0, a1, a2, a3);
    uint32_t r3 = r0 - 1;
    return (uint32_t)(r3 == 0);
}
