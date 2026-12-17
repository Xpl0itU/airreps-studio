/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0834688a — S605 CM4 image, flash 0x0834688A, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834688a__0834688a.c.
 *
 * Original disassembly:
 *   mov r3, r1
 *   mov r1, r2
 *   lsls r1, r1, #2
 *   mov r2, r0
 *   mov r0, r3
 *   b.w ext_08346820
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346820(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834688a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r1 = a2;
    r1 = r1 << 2;
    uint32_t r2 = a0;
    uint32_t r0 = r3;
    return ext_08346820(r0, r1, r2, r3);
}
