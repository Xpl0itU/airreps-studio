/*
 * fn_0833dcf8 — S705 CM4 image, flash 0x0833dcf8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   mov.w r2, #0x10000000
 *   str r2, [r3]
 *   dsb.w sy
 *   isb.w sy
 *   bx lr
 *   .word 0xe000ed04  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833dcf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xe000ed04;
    uint32_t r2 = 0x10000000u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3) = r2;
    __asm__ volatile("dsb sy" ::: "memory");
    __asm__ volatile("isb sy" ::: "memory");
    return a0;
}
