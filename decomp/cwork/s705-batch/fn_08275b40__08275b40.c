/*
 * fn_08275b40 — S705 CM4 image, flash 0x08275b40, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   cmp r1, r3
 *   bne .L8275b50_08275b40
 *   movs r2, #0
 *   ldr r0, [pc, #0xc]
 *   mov r1, r2
 *   b.w ext_081fd538
 *   .L8275b50_08275b40:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14ffff02  @ pool +0x14
 *   .word 0x1000ffff  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd538(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08275b40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14ffff02;
    if (a1 == r3)
        return ext_081fd538(0x1000ffff, 0, 0, r3);
    return 0;
}
