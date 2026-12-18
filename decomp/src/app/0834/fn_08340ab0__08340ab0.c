/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08340ab0 — S605 CM4 image, flash 0x08340AB0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08340ab0__08340ab0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #1
 *   bl ext_083627bc
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083627bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08340ab0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_083627bc(1u, a0, a2, a3);
    return 0;
}
