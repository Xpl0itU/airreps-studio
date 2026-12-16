/*
 * fn_08206bc8 — S705 CM4 image, flash 0x08206bc8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   strh r0, [r3]
 *   movs r2, #1
 *   mov r3, r0
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08302348
 *   .word 0x14207158  @ pool +0x10
 *   .word 0x06068022  @ pool +0x14
 *   .word 0x08330a84  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08206bc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint16_t *)(uintptr_t)0x14207158 = (uint16_t)a0;
    return ext_08302348(0x08330a84, 0x06068022, 1, a0);
}
