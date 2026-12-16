/*
 * fn_082c76ec — S705 CM4 image, flash 0x082c76ec, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r0, #0x257]
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldrh r2, [r3]
 *   strh.w r2, [r0, #0x258]
 *   ldrh r3, [r3, #2]
 *   strh.w r3, [r0, #0x25a]
 *   bx lr
 *   .word 0x14242a1c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c76ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x257) = (uint8_t)r3;
    r3 = *(uint32_t *)(uintptr_t)0x14242a1cu;
    r2 = *(uint16_t *)(uintptr_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x258) = (uint16_t)r2;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 2);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x25a) = (uint16_t)r3;
    return a0;
}
