/*
 * fn_082bbf5c — S605 CM4 image, flash 0x082BBF5C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movs r2, #2
 *   movs r1, #0x1a
 *   mov r0, r5
 *   bl ext_082d150c
 *   movs r3, #0x18
 *   b ext_082bbe6e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bbe6e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d150c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bbf5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    a3 = 0;
    a2 = 2;
    a1 = 0x1a;
    a0 = r5;
    ext_082d150c(a0, a1, a2, a3);
    a3 = 0x18;
    return ext_082bbe6e(a0, a1, a2, a3);
}
