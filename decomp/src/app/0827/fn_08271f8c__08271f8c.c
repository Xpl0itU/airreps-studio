/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08271f8c — S705 CM4 image, flash 0x08271F8C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08271f8c__08271f8c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271eac
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271eac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08271f8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08271eac(a0, a1, a2, a3);
    return 0;
}
