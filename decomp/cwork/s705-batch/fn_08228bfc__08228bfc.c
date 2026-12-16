/*
 * fn_08228bfc — S705 CM4 image, flash 0x08228bfc, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrb r0, [r3, #1]
 *   bx lr
 *   .word 0x1423565c  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08228bfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint8_t *)((uint8_t *)(uintptr_t)0x1423565cu + 1);
}
