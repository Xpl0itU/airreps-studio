/*
 * Conversion proof (Task EU, 2026-12-18): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Coverage: basic-block coverage 3/3 blocks over the verify_band coverage case set (128 completed runs); extended differential: 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-regen-full.json, decomp/cwork/adjudication-s605-regen.json.
 * fn_08304d28 — S605 CM4 image, flash 0x08304D28, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate regenerated externally (OpenRouter route; Task EU regeneration of the Task EO stay set) from the original disassembly and proof-gated by Task EU; candidate source: decomp/cwork/s605-regen/fn_08304d28__08304d28.c.
 *
 * Original disassembly:
 *   cbz r1, .L8304d3e_08304d28
 *   cmp r2, #0xff
 *   ittet hi
 *   movhi r3, #0x8a
 *   strhi r3, [r0]
 *   strbls r2, [r1]
 *   movhi.w r0, #-1
 *   it ls
 *   movls r0, #1
 *   bx lr
 *   mov r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08304d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3;
    if (a1 == 0) {
        return a1;
    }
    if (a2 > 0xffu) {
        r3 = 0x8a;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x0) = r3;
        r0 = 0xffffffffu;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0x0) = (uint8_t)a2;
        r0 = 1;
    }
    return r0;
}
