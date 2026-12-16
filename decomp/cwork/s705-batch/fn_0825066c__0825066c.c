/*
 * fn_0825066c — S705 CM4 image, flash 0x0825066c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldr r3, [pc, #4]
 * ldrb r0, [r3, #1]
 * bx lr
 * .word 0x14207844  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825066c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14207844;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return r0;
}
