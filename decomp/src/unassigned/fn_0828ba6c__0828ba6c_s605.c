/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_0828ba6c — S605 CM4 image, flash 0x0828BA6C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_0828ba6c__0828ba6c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828d580
 *   movs r0, #0xff
 *   bl ext_0828c6c0
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   movs r2, #8
 *   movs r1, #0
 *   b.w ext_08264998
 *   .word 0x142413f4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c6c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d580(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828ba6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0828d580(a0, a1, a2, a3);
    ext_0828c6c0(0xff, a1, a2, a3);
    return ext_08264998(0x142413f4, 0, 8, a3);
}
