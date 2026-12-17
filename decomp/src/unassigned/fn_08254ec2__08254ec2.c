/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08254ec2 — S605 CM4 image, flash 0x08254EC2, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08254ec2__08254ec2.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0xd
 *   mov r0, r2
 *   b.w ext_082541b4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082541b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08254ec2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0xd;
    uint32_t r0 = r2;
    return ext_082541b4(r0, r1, r2, a3);
}
