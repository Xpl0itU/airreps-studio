/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08274404 — S705 CM4 image, flash 0x08274404, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08274404__08274404.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   bl ext_08274294
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08274294(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274404(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08274294(a2, a1, a2, a3);
    return 0;
}
