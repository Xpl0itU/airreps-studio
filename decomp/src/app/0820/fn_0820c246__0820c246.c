/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0820c246 — S705 CM4 image, flash 0x0820C246, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c246__0820c246.c.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L820c254_0820c246
 *   0c24a_0820c246:
 *   mov r3, r0
 *   ldr r0, [r0]
 *   cmp r0, #0
 *   bne .L820c24a_0820c246
 *   mov r0, r3
 *   0c254_0820c246:
 *   ldr r3, [r0]
 *   str r3, [r1]
 *   str r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820c246(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3;
    if (r2 != 1) goto L820c254_0820c246;
L820c24a_0820c246:
    r3 = r0;
    r0 = *(uint32_t *)(uintptr_t)r0;
    if (r0 != 0) goto L820c24a_0820c246;
    r0 = r3;
L820c254_0820c246:
    r3 = *(uint32_t *)(uintptr_t)r0;
    *(uint32_t *)(uintptr_t)r1 = r3;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
