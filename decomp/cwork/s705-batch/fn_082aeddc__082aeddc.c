/*
 * fn_082aeddc — S705 CM4 image, flash 0x082aeddc, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldrh r3, [r1]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #6
 *   add r1, r3
 *   add.w r0, r0, r4, lsl #3
 *   bl ext_08301508
 *   lsls r4, r4, #3
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3, r4]
 *   pop {r4, pc}
 *   .word 0xb0010374  @ pool +0x20
 *   .word 0xb001037a  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082aeddc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    uint32_t r0 = 0xb0010374;
    uint32_t r2 = 6;
    uint32_t r1 = a1 + r3;
    r0 = r0 + (r4 << 3);
    r0 = ext_08301508(r0, r1, r2, r3);
    r4 = r4 << 3;
    r3 = 0xb001037a;
    r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r4) = (uint8_t)r2;
    return r0;
}
