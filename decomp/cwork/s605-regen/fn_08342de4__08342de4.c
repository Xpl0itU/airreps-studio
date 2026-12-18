/*
 * fn_08342de4 — S605 CM4 image, flash 0x08342DE4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, lr
 *   bl ext_08342c94
 *   cbz r0, .L8342df2_08342de4
 *   str.w r4, [r0, #-0x8]
 * .L8342df2_08342de4:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342c94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08342de4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t lr = 0;
    uint32_t r0;

    r4 = lr;
    r0 = ext_08342c94(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L8342df2_08342de4;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 - 0x8) = r4;
L8342df2_08342de4:
    return r0;
}
