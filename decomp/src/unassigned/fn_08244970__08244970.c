/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08244970 — S605 CM4 image, flash 0x08244970, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08244970__08244970.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r3, #1
 *   mov r4, r1
 *   add r2, sp, #4
 *   movs r1, #0xf
 *   bl ext_08244818
 *   ldrb.w r3, [sp, #4]
 *   strb r3, [r4]
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08244818(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08244970(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stk[2];
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;

    stk[0] = a0;
    stk[1] = a1;
    r3 = 1;
    r4 = a1;
    r2 = (uint32_t)(uintptr_t)&stk[1];
    r1 = 0xf;
    r0 = ext_08244818(a0, r1, r2, r3);
    r3 = *(uint8_t *)(uintptr_t)&stk[1];
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    return r0;
}
