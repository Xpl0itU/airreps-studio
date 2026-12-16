/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0826561c — S705 CM4 image, flash 0x0826561C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826561c__0826561c.c.
 *
 * Original disassembly:
 *   movs r1, #4
 *   movs r0, #0
 *   b.w ext_081d0528
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0528(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826561c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 4;
    uint32_t r0 = 0;
    return ext_081d0528(r0, r1, a2, a3);
}
