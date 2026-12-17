/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ecdb0 — S605 CM4 image, flash 0x082ECDB0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ecdb0__082ecdb0.c.
 *
 * Original disassembly:
 *   push {r4}
 *   mov.w r4, #0x900
 *   str r4, [r1]
 *   mov.w r1, #0x1000
 *   str r1, [r0]
 *   movw.w r0, #0x2c24
 *   str r0, [r2]
 *   movs r2, #0
 *   str r2, [r3]
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ecdb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0x900;
    *(uint32_t *)(uintptr_t)r1 = r4;
    r1 = 0x1000;
    *(uint32_t *)(uintptr_t)r0 = r1;
    r0 = 0x2c24;
    *(uint32_t *)(uintptr_t)r2 = r0;
    r2 = 0;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return r0;
}
