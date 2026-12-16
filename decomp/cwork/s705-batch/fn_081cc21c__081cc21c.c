/*
 * fn_081cc21c — S705 CM4 image, flash 0x081cc21c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   str r3, [r0, #0x14]
 *   bx lr
 *   .word 0x01010801  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc21c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x01010801;
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r3;
    return a0;
}
