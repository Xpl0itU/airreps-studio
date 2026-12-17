/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cc95c — S605 CM4 image, flash 0x081CC95C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cc95c__081cc95c.c.
 *
 * Original disassembly:
 *   sub.w r2, r0, #8
 *   uxtb r3, r2
 *   cmp r3, #3
 *   mov.w r3, #1
 *   itete ls
 *   lslls r3, r2
 *   ldrhi r2, [pc, #0xc]
 *   ldrls r2, [pc, #0x10]
 *   subhi r0, #0xc
 *   it hi
 *   lslhi r3, r0
 *   str r3, [r2]
 *   bx lr
 *   .word 0xc9000078  @ pool +0x20
 *   .word 0xa00a0078  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc95c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0 - 8u;
    uint32_t r3 = r2 & 0xffu;
    uint32_t r0 = a0;
    int ls = (r3 <= 3u);
    r3 = 1u;
    if (ls) {
        uint32_t sh = r2 & 0xffu;
        r3 = (sh >= 32u) ? 0u : (r3 << sh);
        *(uint32_t *)(uintptr_t)0xa00a0078u = r3;
    } else {
        r0 = r0 - 0xcu;
        {
            uint32_t sh = r0 & 0xffu;
            r3 = (sh >= 32u) ? 0u : (r3 << sh);
        }
        *(uint32_t *)(uintptr_t)0xc9000078u = r3;
    }
    return r0;
}
