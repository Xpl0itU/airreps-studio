/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820dfb4 — S705 CM4 image, flash 0x0820DFB4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820dfb4__0820dfb4.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r2, #4
 *   ldr r0, [pc, #4]
 *   b.w ext_0820e48a
 *   .word 0x1423308c  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820dfb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3 = a3;
    r1 = a0;
    r2 = 4;
    r0 = 0x1423308c;
    return ext_0820e48a(r0, r1, r2, r3);
}
