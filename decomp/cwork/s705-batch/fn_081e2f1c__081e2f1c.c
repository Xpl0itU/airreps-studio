/*
 * fn_081e2f1c — S705 CM4 image, flash 0x081e2f1c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   movs r2, #0x38
 *   mla.w r0, r2, r0, r3
 *   movs r3, #0
 *   str r3, [r0, #0x14]
 *   str r3, [r0, #0x18]
 *   bx lr
 *   .word 0x14206db0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e2f1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206db0;
    uint32_t r2 = 0x38;
    a0 = r2 * a0 + r3;
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = r3;
    return a0;
}
