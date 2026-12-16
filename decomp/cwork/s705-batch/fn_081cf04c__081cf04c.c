/*
 * fn_081cf04c — S705 CM4 image, flash 0x081cf04c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   add r0, sp, #4
 *   str r4, [sp, #4]
 *   bl ext_081cf58c
 *   cbnz r0, .L81cf060_081cf04c
 *   ldr r0, [sp, #4]
 *   .L81cf05c_081cf04c:
 *   add sp, #8
 *   pop {r4, pc}
 *   .L81cf060_081cf04c:
 *   mov r0, r4
 *   b .L81cf05c_081cf04c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf58c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf04c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t slot = 0;
    uint32_t r0 = (uint32_t)(uintptr_t)&slot;
    slot = r4;
    r0 = ext_081cf58c(r0, a1, a2, a3);
    if (r0 != 0) {
        goto L81cf060_081cf04c;
    }
    r0 = slot;
L81cf05c_081cf04c:
    return r0;
L81cf060_081cf04c:
    r0 = r4;
    goto L81cf05c_081cf04c;
}
