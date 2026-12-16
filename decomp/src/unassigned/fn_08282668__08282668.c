/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 52 seeded input cases (76 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 52 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08282668 — S705 CM4 image, flash 0x08282668, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08282668__08282668.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r2, [pc, #0x18]
 *   add r1, r0
 *   movs r3, #0xff
 *   .L8282670_08282668:
 *   cmp r0, r1
 *   bne .L828267a_08282668
 *   mvns r0, r3
 *   uxtb r0, r0
 *   pop {r4, pc}
 *   .L828267a_08282668:
 *   ldrb.w r4, [r0], #1
 *   eors r3, r4
 *   ldrb r3, [r2, r3]
 *   b .L8282670_08282668
 *   .word 0x083251b2  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08282668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1 + r0;
    uint32_t r2 = 0x083251b2;
    uint32_t r3 = 0xff;
    uint32_t r4;
L8282670_08282668:
    if (r0 == r1) {
        r0 = ~r3;
        r0 = r0 & 0xff;
        return r0;
    }
L828267a_08282668:
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r0);
    r0 += 1;
    r3 ^= r4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + r3);
    goto L8282670_08282668;
}
