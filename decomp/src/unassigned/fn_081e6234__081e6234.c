/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e6234 — S705 CM4 image, flash 0x081E6234, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e6234__081e6234.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08301568
 *   ldr r3, [pc, #4]
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x142306f4  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301568(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e6234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301568(a0, a1, a2, a3);
    uint32_t r3 = 0x142306f4;
    *(uint32_t *)(uintptr_t)r3 = r0;
    return r0;
}
