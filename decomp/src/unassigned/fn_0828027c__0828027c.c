/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0828027c — S605 CM4 image, flash 0x0828027C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828027c__0828027c.c.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L828028a_0828027c
 *   .L8280280_0828027c:
 *   mov r3, r0
 *   ldr r0, [r0]
 *   cmp r0, #0
 *   bne .L8280280_0828027c
 *   mov r0, r3
 *   .L828028a_0828027c:
 *   ldr r3, [r0]
 *   str r3, [r1]
 *   str r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828027c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3;
    if (a2 != 1) {
        goto L828028a_0828027c;
    }
L8280280_0828027c:
    r3 = r0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    if (r0 != 0) {
        goto L8280280_0828027c;
    }
    r0 = r3;
L828028a_0828027c:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    *(uint32_t *)((uint8_t *)(uintptr_t)r1) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r1;
    return r0;
}
