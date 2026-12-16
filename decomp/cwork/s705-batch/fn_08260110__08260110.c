/*
 * fn_08260110 — S705 CM4 image, flash 0x08260110, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0xb
 *   ldr r0, [pc, #0x14]
 *   movs r1, #0
 *   bl ext_08262838
 *   ldr r2, [pc, #0x10]
 *   movs r3, #0
 *   strb r3, [r2]
 *   ldr r2, [pc, #0x10]
 *   strh r3, [r2]
 *   ldr r2, [pc, #0x10]
 *   strb r3, [r2]
 *   pop {r3, pc}
 *   .word 0x1423ffde  @ pool +0x1c
 *   .word 0x1423ffcb  @ pool +0x20
 *   .word 0x1423ffec  @ pool +0x24
 *   .word 0x1423ffcc  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08260110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x1423ffdeu;
    r0 = ext_08262838(r0, 0, 0xb, a3);
    uint32_t r3 = 0;
    *(uint8_t *)(uintptr_t)0x1423ffcb = (uint8_t)r3;
    *(uint16_t *)(uintptr_t)0x1423ffec = (uint16_t)r3;
    *(uint8_t *)(uintptr_t)0x1423ffcc = (uint8_t)r3;
    return r0;
}
