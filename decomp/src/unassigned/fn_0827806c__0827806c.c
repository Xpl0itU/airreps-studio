/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827806c — S605 CM4 image, flash 0x0827806C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827806c__0827806c.c.
 *
 * Original disassembly:
 *   mov r2, r0
 *   cbz r0, .L8278084_0827806c
 *   movs r0, #0
 *   .L8278072_0827806c:
 *   cbz r0, .L8278076_0827806c
 *   bx lr
 *   .L8278076_0827806c:
 *   ldrb.w r3, [r2, #0x37]
 *   adds r3, #1
 *   uxtb r0, r3
 *   strb.w r0, [r2, #0x37]
 *   b .L8278072_0827806c
 *   .L8278084_0827806c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827806c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = a0;
    if (r0 == 0)
        goto L8278084_0827806c;
    r0 = 0;
L8278072_0827806c:
    if (r0 != 0)
        return r0;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37);
    r3 = r3 + 1;
    r0 = r3 & 0xffu;
    *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x37) = (uint8_t)r0;
    goto L8278072_0827806c;
L8278084_0827806c:
    return r0;
}
