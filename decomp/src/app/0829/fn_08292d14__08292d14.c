/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08292d14 — S705 CM4 image, flash 0x08292D14, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08292d14__08292d14.c.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   ittte ls
 *   ldrls r3, [pc, #8]
 *   strbls r0, [r3]
 *   movls r0, #0
 *   movhi r0, #1
 *   bx lr
 *   .word 0x14208b3e  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08292d14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 3) {
        uint32_t r3 = 0x14208b3e;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
        return 0;
    } else {
        return 1;
    }
}
