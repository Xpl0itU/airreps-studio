/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082381ba — S605 CM4 image, flash 0x082381BA, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082381ba__082381ba.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #6
 *   bl ext_081d97f8
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d97f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082381ba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    uint32_t r0 = 6;
    (void)ext_081d97f8(r0, r1, r2, a3);
    return 0;
}
