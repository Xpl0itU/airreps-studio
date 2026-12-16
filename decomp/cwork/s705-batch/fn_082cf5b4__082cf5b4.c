/*
 * fn_082cf5b4 — S705 CM4 image, flash 0x082cf5b4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r3, [r0, #4]
 *   mov r4, r0
 *   mov r5, r1
 *   cbnz r3, .L82cf5ca_082cf5b4
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movw.w r2, #0x3fa
 *   bl ext_0826404c
 * .L82cf5ca_082cf5b4:
 *   ldr r3, [r4, #4]
 *   str r5, [r3, #0x14]
 *   pop {r3, r4, r5, pc}
 *   .word 0x08328645  @ pool +0x1c
 *   .word 0x0832677d  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf5b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x4);
    uint32_t r0 = a0;
    if (r3 == 0) {
        uint32_t r1 = 0x08328645;
        r0 = 0x0832677d;
        uint32_t r2 = 0x3fa;
        r0 = ext_0826404c(r0, r1, r2, r3);
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x4);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = r5;
    return r0;
}
