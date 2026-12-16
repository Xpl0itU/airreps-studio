/*
 * fn_081d364c — S705 CM4 image, flash 0x081d364c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0xc]
 *   ldr r2, [pc, #0x10]
 *   muls r1, r0, r1
 *   ldr r0, [pc, #0x10]
 *   movs r3, #0
 *   ldr r0, [r0]
 *   b.w ext_081cd35c
 *   .word 0x0036ee80  @ pool +0x10
 *   .word 0x081d4165  @ pool +0x14
 *   .word 0x14209e90  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd35c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d364c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 * 0x0036ee80u;
    uint32_t r2 = 0x081d4165u;
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14209e90u;
    return ext_081cd35c(r0, r1, r2, 0);
}
