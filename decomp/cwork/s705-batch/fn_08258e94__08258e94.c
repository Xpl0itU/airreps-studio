/*
 * fn_08258e94 — S705 CM4 image, flash 0x08258e94, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   cbz r2, .L8258ea0_08258e94
 *   ldrb r0, [r2, #1]
 *   .L8258e9e_08258e94:
 *   pop {r3, pc}
 *   .L8258ea0_08258e94:
 *   ldr r0, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   bl ext_08302348
 *   movs r0, #2
 *   b .L8258e9e_08258e94
 *   .word 0x1423ae24  @ pool +0x18
 *   .word 0x08330db0  @ pool +0x1c
 *   .word 0x060b7bb4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258e94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x1423ae24u;
    r2 = *(uint32_t *)(uintptr_t)0x1423ae24;
    if (r2 == 0) goto L8258ea0_08258e94;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 1);
    return r0;
L8258ea0_08258e94:
    r0 = 0x08330db0u;
    r1 = 0x060b7bb4u;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = 2;
    return r0;
}
