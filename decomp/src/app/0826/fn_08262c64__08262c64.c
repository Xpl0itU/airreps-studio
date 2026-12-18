/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08262c64 — S705 CM4 image, flash 0x08262C64, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08262c64__08262c64.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [pc, #0x14]
 *   .L8262c68_08262c64:
 *   cmp r3, r2
 *   bne .L8262c6e_08262c64
 *   bx lr
 *   .L8262c6e_08262c64:
 *   ldrb.w r1, [r3], #1
 *   strb.w r1, [r0], #1
 *   b .L8262c68_08262c64
 *   .word 0xa20a0720  @ pool +0x14
 *   .word 0xa20a0730  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08262c64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa20a0720;
    uint32_t r2 = 0xa20a0730;
    uint32_t r0 = a0;
    uint32_t r1;

L8262c68_08262c64:
    if (r3 != r2) {
        r1 = *(uint8_t *)(uintptr_t)r3;
        r3 = r3 + 1;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r1;
        r0 = r0 + 1;
        goto L8262c68_08262c64;
    }
    return r0;
}
