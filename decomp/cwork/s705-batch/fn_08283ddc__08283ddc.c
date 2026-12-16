/*
 * fn_08283ddc — S705 CM4 image, flash 0x08283ddc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x14]
 *   mov r3, r0
 *   ldr r0, [r2]
 * .L8283de2_08283ddc:
 *   cbnz r0, .L8283de6_08283ddc
 * .L8283de4_08283ddc:
 *   bx lr
 * .L8283de6_08283ddc:
 *   ldrh r1, [r0, #0xe]
 *   ldr r2, [r0]
 *   cmp r1, r3
 *   beq .L8283de4_08283ddc
 *   mov r0, r2
 *   b .L8283de2_08283ddc
 *   .word 0x142413e5  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08283ddc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142413e5;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3 = a0;
L8283de2_08283ddc:
    if (r0 == 0)
        goto L8283de4_08283ddc;
L8283de6_08283ddc:
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0xe);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
    if (r1 == r3)
        goto L8283de4_08283ddc;
    r0 = r2;
    goto L8283de2_08283ddc;
L8283de4_08283ddc:
    return r0;
}
