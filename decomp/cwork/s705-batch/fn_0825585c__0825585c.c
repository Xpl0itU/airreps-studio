/*
 * fn_0825585c — S705 CM4 image, flash 0x0825585c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L8255874_0825585c
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x18]
 *   ldrb r3, [r3]
 *   strb r3, [r0]
 *   movs r2, #1
 *   ldr r0, [pc, #0x14]
 *   bl ext_08302348
 *   movs r0, #0
 *   .L8255872_0825585c:
 *   pop {r3, pc}
 *   .L8255874_0825585c:
 *   movs r0, #1
 *   b .L8255872_0825585c
 *   .word 0x1423ad4c  @ pool +0x1c
 *   .word 0x060b47d8  @ pool +0x20
 *   .word 0x08330db0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825585c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    if (r0 == 0) {
        return 1;
    }
    r3 = 0x1423ad4c;
    r1 = 0x060b47d8;
    r3 = *(uint8_t *)(uintptr_t)r3;
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    r2 = 1;
    r0 = 0x08330db0;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}
