/*
 * fn_082543f4 — S705 CM4 image, flash 0x082543f4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrb r0, [r3]
 *   bx lr
 *   .word 0x1423ad08  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082543f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x1423ad08;
    r0 = *(uint8_t *)(uintptr_t)r3;
    return r0;
}
