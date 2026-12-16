/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082dc3fc — S705 CM4 image, flash 0x082DC3FC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082dc3fc__082dc3fc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrb.w r3, [r3, #0x154]
 *   cbz r3, .L82dc40e_082dc3fc
 *   str r0, [sp, #4]
 *   bl ext_082dc06c
 *   ldr r0, [sp, #4]
 *   .L82dc40e_082dc3fc:
 *   movs r1, #0
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_083017d8
 *   .word 0x04025b98  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082dc06c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083017d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082dc3fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t saved;

    r3 = 0x04025b98u;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x154);
    if (r3 == 0) {
        goto L82dc40e_082dc3fc;
    }
    saved = r0;
    r0 = ext_082dc06c(r0, r1, r2, r3);
    r0 = saved;
L82dc40e_082dc3fc:
    r1 = 0;
    return ext_083017d8(r0, r1, r2, r3);
}
