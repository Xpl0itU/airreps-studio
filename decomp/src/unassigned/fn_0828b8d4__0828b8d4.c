/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828b8d4 — S705 CM4 image, flash 0x0828B8D4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828b8d4__0828b8d4.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r3, #3
 *   strh r3, [r0, #0x2a]
 *   mov r4, r0
 *   adds r0, #0x30
 *   bl ext_0828aa38
 *   add r2, sp, #4
 *   str r0, [sp, #4]
 *   movs r1, #9
 *   mov r0, r4
 *   bl ext_0828b698
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828aa38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b698(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828b8d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    uint32_t sp[4];
    sp[0] = r0;
    sp[1] = r1;
    sp[2] = r4;
    r3 = 3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x2a) = (uint16_t)r3;
    r4 = r0;
    r0 = r0 + 0x30;
    r0 = ext_0828aa38(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)&sp[1];
    sp[1] = r0;
    r1 = 9;
    r0 = r4;
    r0 = ext_0828b698(r0, r1, r2, r3);
    return r0;
}
