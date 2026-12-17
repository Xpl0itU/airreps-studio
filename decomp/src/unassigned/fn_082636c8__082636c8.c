/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082636c8 — S605 CM4 image, flash 0x082636C8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082636c8__082636c8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082635cc
 *   ldr r0, [pc, #4]
 *   pop {r3, pc}
 *   .word 0x14208298  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082635cc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082636c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_082635cc(a0, a1, a2, a3);
    return 0x14208298u;
}
