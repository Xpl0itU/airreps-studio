/*
 * fn_08276af4 — S705 CM4 image, flash 0x08276af4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x1c]
 *   mov r4, r0
 *   .L8276afa_08276af4:
 *   ldrh r0, [r4, #0x16]
 *   mov r1, r5
 *   orr.w r0, r0, #0x14000000
 *   bl ext_0827efb0
 *   cbz r0, .L8276b10_08276af4
 *   ldr r0, [r0, #4]
 *   bl ext_0827edc8
 *   b .L8276afa_08276af4
 *   .L8276b10_08276af4:
 *   pop {r3, r4, r5, pc}
 *   .word 0x08276105  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827edc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827efb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08276af4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = 0x08276105;
    uint32_t r1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r0;
L8276afa_08276af4:
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x16);
    r1 = r5;
    r0 |= 0x14000000u;
    r0 = ext_0827efb0(r0, r1, r2, r3);
    if (r0 == 0)
        return r0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r0 = ext_0827edc8(r0, r1, r2, r3);
    goto L8276afa_08276af4;
}
