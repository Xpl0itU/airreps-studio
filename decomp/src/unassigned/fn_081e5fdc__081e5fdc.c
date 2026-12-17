/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e5fdc — S605 CM4 image, flash 0x081E5FDC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e5fdc__081e5fdc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   movs r3, #0
 *   add r2, sp, #4
 *   str r3, [sp, #4]
 *   bl ext_08305228
 *   ldr r0, [sp, #4]
 *   lsrs r0, r0, #5
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   movs r0, r0
 *   push {r4, r5, lr}
 *   sub sp, #0x1c
 *   mov r4, r1
 *   str r0, [sp, #0x14]
 *   mov r5, r2
 *   bl ext_081cf478
 *   ldr r3, [sp, #0x14]
 *   cbz r0, .L81e602a_081e5fdc
 *   strd.w r5, r0, [sp, #4]
 *   ldr r1, [pc, #0x24]
 *   ldr r0, [pc, #0x24]
 *   str r4, [sp]
 *   movs r2, #4
 *   bl ext_08305668
 *   ldr r1, [pc, #0x20]
 *   movw.w r2, #0x1b5
 *   add.w r0, r1, #0x36
 *   add sp, #0x1c
 *   pop.w {r4, r5, lr}
 *   b.w ext_082661f8
 *   .L81e602a_081e5fdc:
 *   add sp, #0x1c
 *   pop {r4, r5, pc}
 *   .word 0x0601b136  @ pool +0x54
 *   .word 0x083352b0  @ pool +0x58
 *   .word 0x0601b197  @ pool +0x5c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf478(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305228(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305668(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5fdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0u;
    uint32_t r5 = 0u;
    uint32_t slot = 0u;
    uint32_t s0 = 0u;
    uint32_t s4 = 0u;
    uint32_t s8 = 0u;
    uint32_t s14 = 0u;
    r3 = 0u;
    r2 = (uint32_t)(uintptr_t)&slot;
    slot = 0u;
    r0 = ext_08305228(r0, r1, r2, r3);
    r0 = slot;
    r0 >>= 5;
    return r0;
    r0 = r0;
    r4 = r1;
    s14 = r0;
    r5 = r2;
    r0 = ext_081cf478(r0, r1, r2, r3);
    r3 = s14;
    if (r0 == 0u) {
        goto L81e602a_081e5fdc;
    }
    s4 = r5;
    s8 = r0;
    r1 = 0x0601b136u;
    r0 = 0x083352b0u;
    s0 = r4;
    r2 = 4u;
    r0 = ext_08305668(r0, r1, r2, r3);
    r1 = 0x0601b197u;
    r2 = 0x1b5u;
    r0 = r1 + 0x36u;
    return ext_082661f8(r0, r1, r2, r3);
L81e602a_081e5fdc:
    return r0;
}
