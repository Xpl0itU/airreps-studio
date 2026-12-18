/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08255152 — S605 CM4 image, flash 0x08255152, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255152__08255152.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0xff
 *   add.w r0, sp, #7
 *   strb.w r3, [sp, #7]
 *   bl ext_08255938
 *   ldrb.w r0, [sp, #7]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   mov r2, r1
 *   movw.w r1, #0xffff
 *   b.w ext_08254f74
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08254f74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255938(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08255152(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t slot7;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0xff;
    uint32_t r0 = (uint32_t)(uintptr_t)&slot7;
    slot7 = (uint8_t)r3;
    (void)ext_08255938(r0, a1, a2, r3);
    r0 = slot7;
    return r0;
    r2 = a1;
    r1 = 0xffff;
    return ext_08254f74(r0, r1, r2, r3);
}
