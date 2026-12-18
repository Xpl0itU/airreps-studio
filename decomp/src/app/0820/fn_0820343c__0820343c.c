/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0820343c — S705 CM4 image, flash 0x0820343C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820343c__0820343c.c.
 *
 * Original disassembly:
 *   cmp r0, #4
 *   bne .L820344e_0820343c
 *   ldrb r0, [r1]
 *   cmp r0, #2
 *   bne .L820344e_0820343c
 *   ldr r3, [r1, #4]
 *   cbnz r3, .L820344e_0820343c
 *   b.w ext_082030bc
 *   .L820344e_0820343c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082030bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820343c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 != 4)
        goto L820344e_0820343c;
    r0 = *(uint8_t *)(uintptr_t)a1;
    if (r0 != 2)
        goto L820344e_0820343c;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    if (r3 != 0)
        goto L820344e_0820343c;
    return ext_082030bc(r0, a1, a2, 0);
L820344e_0820343c:
    return r0;
}
