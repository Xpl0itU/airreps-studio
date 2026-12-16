/*
 * fn_08277f44 — S705 CM4 image, flash 0x08277f44, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r1
 *   bl ext_082763e8
 *   ldrb r3, [r0, #0x18]
 *   cbz r3, .L8277f5a_08277f44
 *   strb.w r5, [r4, #0x21]
 *   movs r0, #0
 *   .L8277f58_08277f44:
 *   pop {r3, r4, r5, pc}
 *   .L8277f5a_08277f44:
 *   ldr r0, [pc, #4]
 *   b .L8277f58_08277f44
 *   .word 0x03fffff1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082763e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08277f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = ext_082763e8(a0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x18);
    if (r3 == 0)
        return 0x03fffff1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x21) = (uint8_t)r5;
    return 0;
}
