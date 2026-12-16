/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d02bc — S705 CM4 image, flash 0x082D02BC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d02bc__082d02bc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x60
 *   movs r1, #0
 *   bl ext_08262838
 *   pop.w {r3, lr}
 *   b.w ext_082d0088
 *   .word 0x142447c4  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0088(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d02bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x142447c4;
    uint32_t r2 = 0x60;
    uint32_t r1 = 0;
    r0 = ext_08262838(r0, r1, r2, a3);
    return ext_082d0088(r0, r1, r2, a3);
}
