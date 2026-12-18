/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08216e0c — S605 CM4 image, flash 0x08216E0C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08216e0c__08216e0c.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   movs r4, #0
 *   .L8216e12_08216e0c:
 *   cmp r4, #8
 *   bne .L8216e18_08216e0c
 *   pop {r3, r4, r5, pc}
 *   .L8216e18_08216e0c:
 *   movs r0, #0
 *   bl ext_08222ad0
 *   str.w r0, [r5, r4, lsl #3]
 *   adds r4, #1
 *   b .L8216e12_08216e0c
 *   .word 0x14233410  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222ad0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08216e0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x14233410u;
    uint32_t r4 = 0;
    uint32_t r0 = a0;
L8216e12_08216e0c:
    if (r4 == 8) {
        return r0;
    }
    r0 = ext_08222ad0(0, a1, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r5 + (r4 << 3)) = r0;
    r4++;
    goto L8216e12_08216e0c;
}
