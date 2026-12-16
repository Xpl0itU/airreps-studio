/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0820c18e — S705 CM4 image, flash 0x0820C18E, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820c18e__0820c18e.c.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L820c19c_0820c18e
 *   .L820c192_0820c18e:
 *   mov r3, r0
 *   ldr r0, [r0]
 *   cmp r0, #0
 *   bne .L820c192_0820c18e
 *   mov r0, r3
 *   .L820c19c_0820c18e:
 *   ldr r3, [r0]
 *   str r3, [r1]
 *   str r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820c18e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3;
    if (a2 == 1) {
        do {
            r3 = r0;
            r0 = *(uint32_t *)(uintptr_t)r0;
        } while (r0 != 0);
        r0 = r3;
    }
    r3 = *(uint32_t *)(uintptr_t)r0;
    *(uint32_t *)(uintptr_t)r1 = r3;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
