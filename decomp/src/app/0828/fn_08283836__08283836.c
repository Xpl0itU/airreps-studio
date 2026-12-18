/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08283836 — S605 CM4 image, flash 0x08283836, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08283836__08283836.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r2, #4
 *   str r1, [sp, #4]
 *   add.w r1, sp, r2
 *   bl ext_0827ff30
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   movs r3, #9
 *   strb.w r3, [r0], #1
 *   b.w ext_08283820
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ff30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283820(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283836(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t sp[4] = { r0, r1, r2, 0 };
    r2 = 4;
    sp[1] = r1;
    r1 = (uint32_t)(uintptr_t)&sp[0] + r2;
    r0 = ext_0827ff30(r0, r1, r2, r3);
    return r0;
    r3 = 9;
    *(uint8_t *)((uintptr_t)r0) = (uint8_t)r3;
    r0 = r0 + 1;
    return ext_08283820(r0, r1, r2, r3);
}
