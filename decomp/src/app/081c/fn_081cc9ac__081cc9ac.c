/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cc9ac — S705 CM4 image, flash 0x081CC9AC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cc9ac__081cc9ac.c.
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
 *   .word 0xc9000010  @ pool +0x20
 *   .word 0xa00a0010  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc9ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r2 = a0 - 8u;
    uint32_t r3 = r2 & 0xffu;
    uint32_t r0 = a0;
    if (r3 <= 3u) {
        uint32_t sh = r2 & 0xffu;
        r3 = 1u << sh;
        r2 = 0xa00a0010u;
        (void)r3;
    } else {
        r2 = 0xc9000010u;
        r0 = a0 - 0xcu;
        uint32_t sh = r0 & 0xffu;
        r3 = (sh >= 32u) ? 0u : (1u << sh);
    }
    *(uint32_t *)(uintptr_t)r2 = r3;
    return r0;
}
