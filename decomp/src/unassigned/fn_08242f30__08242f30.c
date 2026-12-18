/*
 * Conversion proof (Task ET, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 1/1 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-regen-full.json, decomp/cwork/adjudication-s705-regen.json.
 * fn_08242f30 — S705 CM4 image, flash 0x08242F30, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate regenerated externally (OpenRouter route; Task ET regeneration of the Task EK stay set) from the original disassembly and proof-gated by Task ET; candidate source: decomp/cwork/s705-regen/fn_08242f30__08242f30.c.
 *
 * Original disassembly:
 *   vmov.w s15, r0
 *   vcvt.f32.s32 s0, s15
 *   vldr.w s15, [pc, #8]
 *   vmul.f32 s0, s0, s15
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08242f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    union { uint32_t u; float f; } s15;
    float s0;

    s15.u = a0;
    s0 = (float)(int32_t)s15.u;
    s15.u = *(uint32_t *)(uintptr_t)0x08242f44;
    s0 = s0 * s15.f;
    (void)s0;
    return a0;
}
