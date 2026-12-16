/*
 * fn_0826346c — S705 CM4 image, flash 0x0826346c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0xff
 *   str r2, [r3]
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bx lr
 *   .word 0x14240038  @ pool +0x10
 *   .word 0x14240048  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826346c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14240038u;
    uint32_t r2 = 0xff;
    *(uint32_t *)(uintptr_t)r3 = r2;
    r3 = 0x14240048u;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    return a0;
}
