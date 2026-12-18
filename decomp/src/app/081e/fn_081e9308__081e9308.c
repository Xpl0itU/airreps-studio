/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e9308 — S705 CM4 image, flash 0x081E9308, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e9308__081e9308.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [sp, #0x10]
 *   mov r4, r3
 *   bl ext_081e6370
 *   mov r2, r5
 *   mov r1, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_081e5fb4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5fb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6370(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e9308(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp10 = 0;
    uint32_t r5 = sp10;
    uint32_t r4 = a3;
    uint32_t r0 = ext_081e6370(a0, a1, a2, a3);
    uint32_t r2 = r5;
    uint32_t r1 = r4;
    return ext_081e5fb4(r0, r1, r2, a3);
}
