/*
 * fn_082bbf34 — S605 CM4 image, flash 0x082BBF34, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   str r3, [sp]
 *   movs r2, #0
 *   movs r3, #2
 *   movs r1, #0x31
 *   mov r0, r5
 *   bl ext_082d14ec
 *   movs r3, #0x17
 *   b ext_082bbe6e
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082bbe6e(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082d14ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbf34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t sp[1];

    a3 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0) = a3;
    a2 = 0;
    a3 = 2;
    a1 = 0x31;
    a0 = r5;
    a0 = ext_082d14ec(a0, a1, a2, a3);
    a3 = 0x17;
    return ext_082bbe6e(a0, a1, a2, a3);
}
