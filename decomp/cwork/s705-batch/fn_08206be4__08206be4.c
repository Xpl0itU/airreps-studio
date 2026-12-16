/*
 * fn_08206be4 — S705 CM4 image, flash 0x08206be4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   push {r3, lr}
 *   bls .L8206bf8_08206be4
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   ldr r0, [pc, #0x10]
 * .L8206bf6_08206be4:
 *   pop {r3, pc}
 * .L8206bf8_08206be4:
 *   ldr r3, [pc, #0x10]
 *   strb r0, [r3]
 *   movs r0, #0
 *   b .L8206bf6_08206be4
 *   .word 0x08330a84  @ pool +0x1c
 *   .word 0x06068079  @ pool +0x20
 *   .word 0x03fffff1  @ pool +0x24
 *   .word 0x1423295c  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08206be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 <= 1) {
        *(uint8_t *)(uintptr_t)0x1423295c = (uint8_t)a0;
        r0 = 0;
    } else {
        (void)ext_08302348(0x08330a84, 0x06068079, 0, a3);
        r0 = 0x03fffff1;
    }
    return r0;
}
