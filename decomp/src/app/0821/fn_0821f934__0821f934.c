/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0821f934 — S705 CM4 image, flash 0x0821F934, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821f934__0821f934.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   movs r3, #6
 *   movs r1, #4
 *   b.w ext_0821f11c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f11c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f934(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0821f11c(a0, 4, a1, 6);
}
