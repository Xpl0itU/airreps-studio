/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f582c — S605 CM4 image, flash 0x081F582C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f582c__081f582c.c.
 *
 * Original disassembly:
 *   subs r0, #1
 *   uxtb r0, r0
 *   cmp r0, #4
 *   itttt ls
 *   ldrls r3, [pc, #0xc]
 *   movls r2, #0x18
 *   mlals.w r0, r2, r0, r3
 *   ldrbls r0, [r0, #4]
 *   it hi
 *   movhi r0, #0
 *   bx lr
 *   .word 0x142315cc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f582c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (uint8_t)(a0 - 1);
    if (r0 <= 4) {
        uint32_t r3 = 0x142315cc;
        uint32_t r2 = 0x18;
        r0 = r2 * r0 + r3;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4);
    } else {
        r0 = 0;
    }
    return r0;
}
