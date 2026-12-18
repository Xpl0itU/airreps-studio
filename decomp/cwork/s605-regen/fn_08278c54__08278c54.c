/*
 * fn_08278c54 — S605 CM4 image, flash 0x08278C54, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x1c]
 *   mov r4, r0
 *   .L8278c5a_08278c54:
 *   ldrh r0, [r4, #0x16]
 *   mov r1, r5
 *   orr.w r0, r0, #0x14000000
 *   bl ext_08281110
 *   cbz r0, .L8278c70_08278c54
 *   ldr r0, [r0, #4]
 *   bl ext_08280f28
 *   b .L8278c5a_08278c54
 *   .L8278c70_08278c54:
 *   pop {r3, r4, r5, pc}
 *   .word 0x08278265
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280f28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281110(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08278c54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;

    r5 = 0x08278265u;
    r4 = a0;
L8278c5a_08278c54:
    a0 = (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x16);
    a1 = r5;
    a0 = a0 | 0x14000000u;
    a0 = ext_08281110(a0, a1, a2, a3);
    if (a0 == 0) {
        return a0;
    }
    a0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    a0 = ext_08280f28(a0, a1, a2, a3);
    goto L8278c5a_08278c54;
}
