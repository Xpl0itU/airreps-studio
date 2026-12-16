/*
 * fn_081e2ae8 — S705 CM4 image, flash 0x081e2ae8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   movs r2, #0x38
 *   uxtb r0, r0
 *   mla.w r0, r2, r0, r3
 *   ldr r0, [r0, #0x18]
 *   bx lr
 *   .word 0x14206db0  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e2ae8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206db0;
    uint32_t r2 = 0x38;
    a0 = a0 & 0xff;
    a0 = r2 * a0 + r3;
    a0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    return a0;
}
