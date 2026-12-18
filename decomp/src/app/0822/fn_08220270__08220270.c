/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08220270 — S605 CM4 image, flash 0x08220270, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08220270__08220270.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0
 *   add r2, sp, #4
 *   movs r1, #8
 *   str r3, [sp, #4]
 *   bl ext_0821f808
 *   ldr r0, [sp, #4]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   mov r2, r1
 *   movs r1, #4
 *   b.w ext_0821fa34
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fa34(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t slot = 0;
    r3 = 0;
    r2 = (uint32_t)(uintptr_t)&slot;
    r1 = 8;
    slot = r3;
    r0 = ext_0821f808(r0, r1, r2, r3);
    r0 = slot;
    return r0;
    r2 = r1;
    r1 = 4;
    return ext_0821fa34(r0, r1, r2, r3);
}
