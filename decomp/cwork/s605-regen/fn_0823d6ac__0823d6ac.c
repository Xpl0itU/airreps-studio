/*
 * fn_0823d6ac — S605 CM4 image, flash 0x0823D6AC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r1
 *   cbz r1, .L823d6b8_0823d6ac
 *   ldr r3, [pc, #8]
 *   movs r1, #0
 *   ldr r3, [r3]
 *   bx r3
 *   .L823d6b8_0823d6ac:
 *   bx lr
 *   .word 0x14207654
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_14207654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823d6ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 0)
        goto L823d6b8_0823d6ac;
    a2 = a1;
    a1 = 0;
    a3 = *(uint32_t *)(uintptr_t)0x0823d6b8;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a3);
    return ext_14207654(a0, a1, a2, a3);
L823d6b8_0823d6ac:
    return a0;
}
