/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835e0ac — S705 CM4 image, flash 0x0835E0AC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835e0ac__0835e0ac.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrh.w r2, [r1, r0, lsl #1]
 *   strb r0, [r3]
 *   ldr r3, [pc, #0x14]
 *   strh r2, [r3]
 *   cbnz r0, .L835e0c0_0835e0ac
 *   ldrh r0, [r1]
 *   b.w ext_0835dec4
 *   .L835e0c0_0835e0ac:
 *   ldrh r0, [r1, #2]
 *   b.w ext_0835dfb8
 *   .word 0x1420909c  @ pool +0x1c
 *   .word 0x1420909e  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835dec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835dfb8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835e0ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + (a0 << 1));
    *(uint8_t *)(uintptr_t)0x1420909c = a0;
    *(uint16_t *)(uintptr_t)0x1420909e = r2;
    uint32_t r0;
    if (a0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
        return ext_0835dfb8(r0, a1, r2, 0x1420909e);
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a1);
    return ext_0835dec4(r0, a1, r2, 0x1420909e);
}
