/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082aa12a — S605 CM4 image, flash 0x082AA12A, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082aa12a__082aa12a.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r2
 *   movs r4, #0xc
 *   strh.w r4, [r3], #0xc
 *   strb r1, [r2, #0xc]
 *   strb r0, [r3, #1]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082aa12a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r4 = 0xc;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r4;
    r3 = r3 + 0xc;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xc) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)a0;
    return a0;
}
