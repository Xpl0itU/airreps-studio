/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0834d778 — S705 CM4 image, flash 0x0834D778, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0834d778__0834d778.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldrb.w r3, [r4, #0x20]
 *   cbnz r3, .L834d788_0834d778
 *   movs r0, #3
 *   bl ext_0833e960
 *   .L834d788_0834d778:
 *   movs r3, #0xff
 *   str r3, [r4, #0x1c]
 *   movs r3, #0
 *   str r3, [r4, #0x14]
 *   pop {r4, pc}
 *   .word 0x0402445c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e960(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834d778(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a3;
    uint32_t r4 = 0x0402445c;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x20);
    if (r3 == 0) {
        r0 = 3;
        r0 = ext_0833e960(r0, a1, a2, r3);
    }
    r3 = 0xff;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r3;
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x14) = r3;
    return r0;
}
