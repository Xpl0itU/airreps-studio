/*
 * fn_081fb2ec — S865 CM4 image, flash 0x081fb2ec, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 *   mov r4, r3
 * .L81fb2f2_081fb2ec:
 *   sxtb r2, r3
 *   cmp r1, r2
 *   bgt .L81fb2fa_081fb2ec
 *   pop {r4, pc}
 * .L81fb2fa_081fb2ec:
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fb2f2_081fb2ec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb2ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4 = r3;
    int32_t r2;

L81fb2f2_081fb2ec:
    r2 = (int32_t)(int8_t)(uint8_t)r3; /* sxtb r2, r3 */
    if ((int32_t)a1 > r2) {
        goto L81fb2fa_081fb2ec;
    }
    return a0;

L81fb2fa_081fb2ec:
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L81fb2f2_081fb2ec;
}
