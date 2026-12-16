/*
 * fn_0835ca8c — S705 CM4 image, flash 0x0835ca8c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr.w r3, [r3, #0xb58]
 *   str r3, [r0]
 *   movw.w r3, #0x5555
 *   strh r3, [r0, #4]
 *   movs r3, #0x55
 *   strb r3, [r0, #6]
 *   movs r2, #5
 *   movs r1, #0xff
 *   adds r0, #0xc
 *   b.w ext_0835e210
 *   .word 0x04026c30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e210(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835ca8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x04026c30 + 0xb58);
    *(uint32_t *)(uintptr_t)a0 = r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = 0x5555;
    r3 = 0x55;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6) = r3;
    uint32_t r2 = 5;
    uint32_t r1 = 0xff;
    return ext_0835e210(a0 + 0xc, r1, r2, r3);
}
