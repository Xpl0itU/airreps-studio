/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0827b31c — S605 CM4 image, flash 0x0827B31C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827b31c__0827b31c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   movs r1, #7
 *   movs r2, #0
 *   bl ext_0827c462
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827c462(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827b31c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0827c462(a2, 7, 0, a3);
    return 0;
}
