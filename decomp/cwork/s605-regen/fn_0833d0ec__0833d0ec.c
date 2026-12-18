/*
 * fn_0833d0ec — S605 CM4 image, flash 0x0833D0EC, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   lsls r3, r0, #0xa
 *   ldrb r0, [r0, #9]
 *   movs r6, r0
 *   movs r0, r0
 *   pop {pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833d0ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3;
    uint32_t r6 = 0;

    r0 = a0;
    r3 = r0 << 10;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 9);
    r6 = r0;
    r0 = r0;
    return r0;
}
