/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08283ddc — S705 CM4 image, flash 0x08283DDC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08283ddc__08283ddc.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x14]
 *   mov r3, r0
 *   ldr r0, [r2]
 *   .L8283de2_08283ddc:
 *   cbnz r0, .L8283de6_08283ddc
 *   .L8283de4_08283ddc:
 *   bx lr
 *   .L8283de6_08283ddc:
 *   ldrh r1, [r0, #0xe]
 *   ldr r2, [r0]
 *   cmp r1, r3
 *   beq .L8283de4_08283ddc
 *   mov r0, r2
 *   b .L8283de2_08283ddc
 *   .word 0x142413e5  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08283ddc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142413e5;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3 = a0;
L8283de2_08283ddc:
    if (r0 == 0)
        goto L8283de4_08283ddc;
L8283de6_08283ddc:
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    if (r1 == r3)
        goto L8283de4_08283ddc;
    r0 = r2;
    goto L8283de2_08283ddc;
L8283de4_08283ddc:
    return r0;
}
