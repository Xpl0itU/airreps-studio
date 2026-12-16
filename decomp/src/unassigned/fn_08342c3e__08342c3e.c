/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08342c3e — S705 CM4 image, flash 0x08342C3E, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08342c3e__08342c3e.c.
 *
 * Original disassembly:
 *   mov r3, r1
 *   mov r1, r2
 *   lsls r1, r1, #2
 *   mov r2, r0
 *   mov r0, r3
 *   b.w ext_08342bd4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342bd4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08342c3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r1 = a2 << 2;
    uint32_t r2 = a0;
    uint32_t r0 = r3;
    return ext_08342bd4(r0, r1, r2, r3);
}
