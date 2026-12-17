/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08338244 — S605 CM4 image, flash 0x08338244, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08338244__08338244.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r2]
 *   ldr r1, [r3]
 *   ldr r3, [pc, #0x18]
 *   cbnz r1, .L8338256_08338244
 *   mov.w r2, #-1
 *   .L8338252_08338244:
 *   str r2, [r3]
 *   bx lr
 *   .L8338256_08338244:
 *   ldr r2, [r2]
 *   ldr r2, [r2, #0xc]
 *   ldr r2, [r2]
 *   b .L8338252_08338244
 *   .word 0x1420af64  @ pool +0x1c
 *   .word 0x1420b0e4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08338244(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1420af64u;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r2;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r3;
    r3 = 0x1420b0e4u;
    if (r1 != 0) goto L8338256_08338244;
    r2 = 0xffffffffu;
L8338252_08338244:
    *(uint32_t *)(uintptr_t)r3 = r2;
    return a0;
L8338256_08338244:
    r2 = *(uint32_t *)(uintptr_t)r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0xc);
    r2 = *(uint32_t *)(uintptr_t)r2;
    goto L8338252_08338244;
}
