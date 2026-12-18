/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08352098 — S605 CM4 image, flash 0x08352098, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08352098__08352098.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   cbnz r0, .L83520a2_08352098
 *   strb.w r0, [r3, #0x30e]
 *   bx lr
 *   .L83520a2_08352098:
 *   movs r2, #1
 *   strb.w r2, [r3, #0x30e]
 *   ldr r3, [pc, #0xc]
 *   ldr r2, [r1]
 *   str r2, [r3]
 *   ldrh r2, [r1, #4]
 *   strh r2, [r3, #4]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x1c
 *   .word 0xb0010308  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08352098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r0 = a0;
    uint32_t r2;

    if (r0 != 0) {
        goto L83520a2_08352098;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x30e) = (uint8_t)r0;
    return r0;
L83520a2_08352098:;
    r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x30e) = (uint8_t)r2;
    r3 = 0xb0010308u;
    r2 = *(uint32_t *)(uintptr_t)a1;
    *(uint32_t *)(uintptr_t)r3 = r2;
    r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint16_t)r2;
    return r0;
}
