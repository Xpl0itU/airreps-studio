/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08233fbc — S605 CM4 image, flash 0x08233FBC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08233fbc__08233fbc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   add r2, sp, #4
 *   str r4, [sp, #4]
 *   bl ext_081e2bcc
 *   cbnz r0, .L8233fd6_08233fbc
 *   ldr r0, [sp, #4]
 *   subs r0, r0, r4
 *   it ne
 *   movne r0, #1
 *   .L8233fd2_08233fbc:
 *   add sp, #8
 *   pop {r4, pc}
 *   .L8233fd6_08233fbc:
 *   mov r0, r4
 *   b .L8233fd2_08233fbc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2bcc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08233fbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t slot = 0;
    r2 = (uint32_t)(uintptr_t)&slot;
    slot = r4;
    r0 = ext_081e2bcc(r0, r1, r2, r3);
    if (r0 != 0) {
        goto L8233fd6_08233fbc;
    }
    r0 = slot;
    r0 = r0 - r4;
    if (r0 != 0) {
        r0 = 1;
    }
L8233fd2_08233fbc:
    return r0;
L8233fd6_08233fbc:
    r0 = r4;
    goto L8233fd2_08233fbc;
}
