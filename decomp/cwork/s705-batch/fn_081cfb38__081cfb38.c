/*
 * fn_081cfb38 — S705 CM4 image, flash 0x081cfb38, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   cmp r0, r3
 *   bne .L81cfb4c_081cfb38
 *   movs r1, #0
 *   mov r0, r1
 *   bl ext_081cfe04
 *   movs r0, #0
 *   .L81cfb4a_081cfb38:
 *   pop {r3, pc}
 *   .L81cfb4c_081cfb38:
 *   mov.w r0, #-1
 *   b .L81cfb4a_081cfb38
 *   .word 0xcafe0065  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cfe04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cfb38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xcafe0065u;
    uint32_t r1;
    uint32_t r0;
    if (a0 != r3) {
        goto L81cfb4c_081cfb38;
    }
    r1 = 0;
    r0 = r1;
    r0 = ext_081cfe04(r0, r1, a2, r3);
    r0 = 0;
L81cfb4a_081cfb38:
    return r0;
L81cfb4c_081cfb38:
    r0 = 0xFFFFFFFFu;
    goto L81cfb4a_081cfb38;
}
