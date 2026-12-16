/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823c980 — S705 CM4 image, flash 0x0823C980, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823c980__0823c980.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0xc]
 *   mov r4, r0
 *   movs r2, #0xb8
 *   bl ext_08301508
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423a0d8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823c980(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = 0x1423a0d8;
    uint32_t r2 = 0xb8;
    uint32_t r4 = r0;
    r0 = ext_08301508(r0, r1, r2, a3);
    r0 = r4;
    return r0;
}
