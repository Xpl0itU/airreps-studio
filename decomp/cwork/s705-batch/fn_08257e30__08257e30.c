/*
 * fn_08257e30 — S705 CM4 image, flash 0x08257e30, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L8257e3c_08257e30
 *   ldrb.w r0, [r3, #0x2c]
 *   bx lr
 *   .L8257e3c_08257e30:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1423ade0  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08257e30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r3 = 0;
    r3 = 0x1423ade0;
    r3 = *(uint32_t *)(uintptr_t)r3;
    if (r3 == 0) {
        return 1;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x2c);
    return r0;
}
