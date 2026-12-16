/*
 * fn_08225e70 — S705 CM4 image, flash 0x08225e70, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8225e7a_08225e70
 *   ldr r3, [pc, #0xc]
 *   str r0, [r3]
 *   movs r0, #0
 *   bx lr
 *   .L8225e7a_08225e70:
 *   mov.w r0, #-1
 *   bx lr
 *   .word 0x14207344  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08225e70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return 0xffffffffu;
    *(uint32_t *)(uintptr_t)0x14207344u = a0;
    return 0;
}
