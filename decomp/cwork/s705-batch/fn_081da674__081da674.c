/*
 * fn_081da674 — S705 CM4 image, flash 0x081DA674, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrh.w r3, [r3, #0x11c]
 *   asr.w r0, r3, r0
 *   and.w r0, r0, #1
 *   bx lr
 *   .word 0x1420a5f4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081da674(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)0x1420a5f4 + 0x11c);
    r3 = (uint32_t)((int32_t)r3 >> a0);
    return r3 & 1;
}
