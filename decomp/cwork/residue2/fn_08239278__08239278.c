/*
 * fn_08239278 — S865 CM4 image, flash 0x08239278, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8239282_08239278
 *   movs r0, #0
 *   str r0, [r1]
 *   str r0, [r2]
 *   bx lr
 * .L8239282_08239278:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8239282_08239278;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = 0;
    return 0;

L8239282_08239278:
    return 0xffffffffu;
}
