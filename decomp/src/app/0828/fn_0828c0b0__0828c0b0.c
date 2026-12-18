/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828c0b0 — S705 CM4 image, flash 0x0828C0B0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828c0b0__0828c0b0.c.
 *
 * Original disassembly:
 *   push {r4}
 *   ldrb r4, [r2, #4]
 *   cmp r4, #0x33
 *   bne .L828c0c0_0828c0b0
 *   ldr.w r4, [sp], #4
 *   b.w ext_0828bda0
 *   .L828c0c0_0828c0b0:
 *   mov r1, r4
 *   adds r2, #8
 *   ldr.w r4, [sp], #4
 *   b.w ext_0828bd74
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828bd74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bda0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828c0b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 4);
    if (r4 == 0x33) {
        return ext_0828bda0(a0, a1, a2, a3);
    }
    a1 = r4;
    a2 = a2 + 8;
    return ext_0828bd74(a0, a1, a2, a3);
}
