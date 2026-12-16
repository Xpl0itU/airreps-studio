/*
 * fn_081d97dc — S705 CM4 image, flash 0x081d97dc, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   str.w r0, [r3, #0xc0]
 *   bx lr
 *   .word 0x1420a518  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d97dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = 0x1420a518;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0xc0) = a0;
    return a0;
}
