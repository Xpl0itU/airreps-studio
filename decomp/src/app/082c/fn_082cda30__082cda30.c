/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082cda30 — S605 CM4 image, flash 0x082CDA30, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082cda30__082cda30.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r3
 *   mov r5, r2
 *   movs r2, #1
 *   bl ext_082cda0c
 *   ldrh r3, [r4]
 *   mov r0, r4
 *   strb r5, [r4, r3]
 *   movs r1, #2
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_082cf578
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cda0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cda30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a3;
    uint32_t r5 = a2;
    a2 = 1;
    a0 = ext_082cda0c(a0, a1, a2, a3);
    uint32_t r3 = *(uint16_t *)(uintptr_t)r4;
    a0 = r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + r3) = (uint8_t)r5;
    a1 = 2;
    return ext_082cf578(a0, a1, a2, r3);
}
