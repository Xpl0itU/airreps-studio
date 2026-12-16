/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08237592 — S705 CM4 image, flash 0x08237592, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08237592__08237592.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #6
 *   bl ext_081d97f4
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d97f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08237592(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    (void)ext_081d97f4(6, r1, r2, a3);
    return 0;
}
