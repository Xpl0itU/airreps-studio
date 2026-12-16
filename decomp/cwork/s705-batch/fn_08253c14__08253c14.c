/*
 * fn_08253c14 — S705 CM4 image, flash 0x08253c14, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r3, lr}
 * ldr r3, [pc, #0x14]
 * ldr r1, [pc, #0x14]
 * ldrb r3, [r3]
 * ldr r0, [pc, #0x14]
 * movs r2, #1
 * bl ext_08302348
 * bl ext_08253990
 * movs r0, #0
 * pop {r3, pc}
 * .word 0x1423acb8  @ pool +0x18
 * .word 0x060b2cc1  @ pool +0x1c
 * .word 0x08330d40  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253990(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253c14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423acb8;
    uint32_t r1 = 0x060b2cc1;
    r3 = *(uint8_t *)(uintptr_t)r3;
    uint32_t r0 = 0x08330d40;
    uint32_t r2 = 1;
    r0 = ext_08302348(r0, r1, r2, r3);
    (void)ext_08253990(r0, r1, r2, r3);
    return 0;
}
