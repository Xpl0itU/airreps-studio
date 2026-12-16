/*
 * fn_081d014c — S705 CM4 image, flash 0x081d014c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #1
 *   strb r2, [r3]
 *   add.w r0, r1, #0x38
 *   movs r2, #0x52
 *   b.w ext_08264098
 *   .word 0x14209b28  @ pool +0x14
 *   .word 0x060032dc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d014c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14209b28u;
    uint32_t r1 = 0x060032dcu;
    uint32_t r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    uint32_t r0 = r1 + 0x38;
    r2 = 0x52;
    return ext_08264098(r0, r1, r2, r3);
}
