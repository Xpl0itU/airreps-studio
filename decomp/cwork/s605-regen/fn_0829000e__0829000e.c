/*
 * fn_0829000e — S605 CM4 image, flash 0x0829000E, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_082816c4
 *   ldr r0, [pc, #0x48]
 *   .L8290014_0829000e:
 *   pop {r4, pc}
 *   ldrb.w r3, [r4, #0x40]
 *   and.w r2, r3, #7
 *   cmp r2, #2
 *   beq .L829002a_0829000e
 *   bl ext_082816c4
 *   ldr r0, [pc, #0x38]
 *   b .L8290014_0829000e
 *   .L829002a_0829000e:
 *   ldr r2, [pc, #0x38]
 *   ldr r2, [r2]
 *   ldrb r2, [r2, #8]
 *   lsls r2, r2, #0x1f
 *   bpl .L8290058_0829000e
 *   ldrb.w r2, [r4, #0xa4]
 *   and.w r2, r2, #7
 *   cmp r2, #2
 *   bne .L8290058_0829000e
 *   orr.w r3, r3, #0x40
 *   strb.w r3, [r4, #0x40]
 *   add.w r0, r4, #0x48
 *   .L829004c_0829000e:
 *   bl ext_08278354
 *   bl ext_082816c4
 *   movs r0, #0
 *   b .L8290014_0829000e
 *   .L8290058_0829000e:
 *   mov r0, r4
 *   b .L829004c_0829000e
 *   .word 0x38000001
 *   .word 0x03fffff1
 *   .word 0x14208530
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278354(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082816c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829000e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;

    a0 = ext_082816c4(a0, a1, a2, a3);
    a0 = 0x38000001u;
L8290014_0829000e:
    return a0;
    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x40);
    a2 = a3 & 7u;
    if (a2 == 2u)
        goto L829002a_0829000e;
    a0 = ext_082816c4(a0, a1, a2, a3);
    a0 = 0x03fffff1u;
    goto L8290014_0829000e;
L829002a_0829000e:
    a2 = *(uint32_t *)(uintptr_t)0x14208530;
    a2 = *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 8);
    a2 = a2 << 0x1f;
    if ((int32_t)a2 >= 0)
        goto L8290058_0829000e;
    a2 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0xa4);
    a2 = a2 & 7u;
    if (a2 != 2u)
        goto L8290058_0829000e;
    a3 = a3 | 0x40u;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x40) = (uint8_t)a3;
    a0 = r4 + 0x48u;
L829004c_0829000e:
    a0 = ext_08278354(a0, a1, a2, a3);
    a0 = ext_082816c4(a0, a1, a2, a3);
    a0 = 0;
    goto L8290014_0829000e;
L8290058_0829000e:
    a0 = r4;
    goto L829004c_0829000e;
}
