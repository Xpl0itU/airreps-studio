/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08253990 — S705 CM4 image, flash 0x08253990, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08253990__08253990.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   movs r3, #0xb
 *   movs r1, #0
 *   .L8253996_08253990:
 *   subs r3, #1
 *   ands.w r3, r3, #0xff
 *   add.w r2, r2, #0x1c
 *   bne .L82539a8_08253990
 *   ldr r2, [pc, #0x10]
 *   strb r3, [r2]
 *   bx lr
 *   .L82539a8_08253990:
 *   strh.w r1, [r2, #-0x18]
 *   b .L8253996_08253990
 *   .word 0x1423aba0  @ pool +0x20
 *   .word 0x1423acb8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08253990(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1423aba0;
    uint32_t r3 = 0xb;
    uint32_t r1 = 0;
L8253996_08253990:
    r3 = r3 - 1;
    r3 = r3 & 0xff;
    r2 = r2 + 0x1c;
    if (r3 != 0) {
        *(uint16_t *)((uint8_t *)(uintptr_t)r2 - 0x18) = (uint16_t)r1;
        goto L8253996_08253990;
    }
    r2 = 0x1423acb8;
    *(uint8_t *)(uintptr_t)r2 = (uint8_t)r3;
    return a0;
}
