/*
 * fn_0834142c — S605 CM4 image, flash 0x0834142C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   .L8341430_0834142c:
 *   mov r0, r4
 *   bl ext_0833eb5c
 *   movs r0, #9
 *   bl ext_0833f1d0
 *   cbz r0, .L8341446_0834142c
 *   ldr r0, [r4]
 *   bl ext_0833eba0
 *   b .L8341430_0834142c
 *   .L8341446_0834142c:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833eb5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833eba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833f1d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834142c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;

    r4 = a0;
L8341430_0834142c:
    a0 = r4;
    ext_0833eb5c(a0, a1, a2, a3);
    a0 = 9;
    a0 = ext_0833f1d0(a0, a1, a2, a3);
    if (a0 != 0) {
        a0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4);
        ext_0833eba0(a0, a1, a2, a3);
        goto L8341430_0834142c;
    }
L8341446_0834142c:
    return a0;
}
