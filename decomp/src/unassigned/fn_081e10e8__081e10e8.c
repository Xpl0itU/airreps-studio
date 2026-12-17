/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e10e8 — S605 CM4 image, flash 0x081E10E8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e10e8__081e10e8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #0
 *   bl ext_08305798
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305798(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e10e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08305798(0, a0, a2, a3);
    return 0;
}
