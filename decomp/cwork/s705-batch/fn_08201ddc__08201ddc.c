/*
 * fn_08201ddc — S705 CM4 image, flash 0x08201ddc, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x18]
 *   movs r1, #4
 *   bl ext_0822b04c
 *   cbz r0, .L8201df6_08201ddc
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_08302348
 *   .L8201df6_08201ddc:
 *   pop {r3, pc}
 *   .word 0x14207048  @ pool +0x1c
 *   .word 0x060616e8  @ pool +0x20
 *   .word 0x083309f8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b04c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08201ddc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = 0x14207048;
    r1 = 4;
    r0 = ext_0822b04c(r0, r1, r2, r3);
    if (r0 == 0) {
        goto L8201df6_08201ddc;
    }
    r1 = 0x060616e8;
    r0 = 0x083309f8;
    r2 = 0;
    return ext_08302348(r0, r1, r2, r3);
L8201df6_08201ddc:
    return r0;
}
