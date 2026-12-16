/*
 * fn_08219a2c — S705 CM4 image, flash 0x08219a2c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldr r3, [pc, #0xc]
 *   str r4, [r3]
 *   pop {r4, pc}
 *   .word 0x0607ccfe  @ pool +0x18
 *   .word 0x0833122c  @ pool +0x1c
 *   .word 0x14207338  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08219a2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r1 = 0x0607ccfe;
    uint32_t r0 = 0x0833122c;
    (void)a1;
    (void)a2;
    (void)a3;
    r0 = ext_08302348(r0, r1, 1, a0);
    uint32_t r3 = 0x14207338;
    *(uint32_t *)(uintptr_t)r3 = r4;
    return r0;
}
