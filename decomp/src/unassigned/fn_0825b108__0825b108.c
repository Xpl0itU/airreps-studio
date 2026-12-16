/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825b108 — S705 CM4 image, flash 0x0825B108, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825b108__0825b108.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   cbz r3, .L825b11a_0825b108
 *   ldrb r2, [r3, #7]
 *   cmp r2, r0
 *   beq .L825b11a_0825b108
 *   strb r0, [r3, #7]
 *   b.w ext_08258d9c
 *   .L825b11a_0825b108:
 *   bx lr
 *   .word 0x1423aec0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08258d9c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b108(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec0;
    if (r3 == 0) {
        return a0;
    }
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7);
    if (r2 == a0) {
        return a0;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)a0;
    return ext_08258d9c(a0, a1, r2, r3);
}
