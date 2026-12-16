/*
 * fn_0823af6c — S705 CM4 image, flash 0x0823af6c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #0x40
 *   mov r4, r0
 *   bl ext_0823bd80
 *   movs r1, #0x40
 *   adds r0, r4, r1
 *   bl ext_0823bd80
 *   movs r3, #0x40
 *   str.w r3, [r4, #0x80]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bd80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823af6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r1 = 0x40;
    r4 = r0;
    r0 = ext_0823bd80(r0, r1, r2, r3);
    r1 = 0x40;
    r0 = r4 + r1;
    r0 = ext_0823bd80(r0, r1, r2, r3);
    r3 = 0x40;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x80) = r3;
    return r0;
}
