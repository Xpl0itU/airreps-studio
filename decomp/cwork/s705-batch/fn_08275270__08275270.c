/*
 * fn_08275270 — S705 CM4 image, flash 0x08275270, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2, #0x10]
 *   str r3, [r0]
 *   cbz r3, .L827527c_08275270
 *   ldrb r0, [r2]
 *   bx lr
 *   .L827527c_08275270:
 *   mov r0, r3
 *   bx lr
 *   .word 0x14240f68  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08275270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14240f68;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x10);
    *(uint32_t *)(uintptr_t)a0 = r3;
    if (r3 == 0)
        return r3;
    return *(uint8_t *)(uintptr_t)r2;
}
