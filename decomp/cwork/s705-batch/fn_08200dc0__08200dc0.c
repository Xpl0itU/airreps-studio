/*
 * fn_08200dc0 — S705 CM4 image, flash 0x08200dc0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   strb r0, [r3]
 *   cbz r1, .L8200dd4_08200dc0
 *   ldr r2, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r3, #0
 *   movs r1, #1
 *   bl ext_082011b4
 *   .L8200dd4_08200dc0:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14207045  @ pool +0x18
 *   .word 0x08200371  @ pool +0x1c
 *   .word 0x88040001  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082011b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08200dc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0x14207045;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r0;
    if (r1 != 0) {
        r2 = 0x08200371;
        r0 = 0x88040001;
        r3 = 0;
        r1 = 1;
        r0 = ext_082011b4(r0, r1, r2, r3);
    }
L8200dd4_08200dc0:
    r0 = 0;
    return r0;
}
