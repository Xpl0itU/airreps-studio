/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081da754 — S705 CM4 image, flash 0x081DA754, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081da754__081da754.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   bl ext_081da740
 *   ldr r3, [r1, #8]
 *   subs r0, r3, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081da740(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da754(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = ext_081da740(a0, r1, a2, a3);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 8);
    return r3 - r0;
}
