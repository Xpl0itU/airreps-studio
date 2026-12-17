/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081d757c — S605 CM4 image, flash 0x081D757C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d757c__081d757c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #5
 *   bl ext_081d97f8
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d97f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d757c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r1;
    uint32_t r0;

    r2 = a1;
    r1 = a0;
    r0 = 5;
    (void)ext_081d97f8(r0, r1, r2, a3);
    r0 = 0;
    return r0;
}
