/*
 * fn_081fe4e2 — S705 CM4 image, flash 0x081FE4E2, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   .L81fe4e2_081fe4e2:
 *   mov r0, r7
 *   mov r2, r4
 *   mov r1, r6
 *   bl ext_08202c4c
 *   movs r0, #0
 *   add sp, #0x18
 *   pop.w {r4, r5, r6, r7, r8, pc}
 *   add.w r3, r7, #-0x50000000
 *   subs r3, #1
 *   cmp r3, #0xa
 *   bhi .L81fe4e2_081fe4e2
 *   adr r2, #4
 *   ldr.w pc, [r2, r3, lsl #2]
 *   b ext_081fdfba
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdfba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08202c4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fe4e2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

L81fe4e2_081fe4e2:
    r0 = r7;
    r2 = r4;
    r1 = r6;
    r0 = ext_08202c4c(r0, r1, r2, r3);
    r0 = 0;
    /* add sp, #0x18 */
    /* pop {r4, r5, r6, r7, r8, pc} */
    r3 = r7 + 0xA0000000u;
    r3 = r3 - 1u;
    if ((uint32_t)r3 > 10u) goto L81fe4e2_081fe4e2;
    r2 = 4;
    /* ldr.w pc, [r2, r3, lsl #2] */
    return ext_081fdfba(r0, r1, r2, r3);
}
