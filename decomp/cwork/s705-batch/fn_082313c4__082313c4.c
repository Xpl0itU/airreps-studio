/*
 * fn_082313c4 — S705 CM4 image, flash 0x082313c4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x18]
 *   push {r4, lr}
 *   mov r0, r1
 *   mov r4, r2
 *   bl ext_081cb184
 *   ldr r1, [pc, #0xc]
 *   mov r2, r0
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_082fe796
 *   .word 0x08302ac0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fe796(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082313c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = *(uint32_t *)(uintptr_t)0x08302ac0;
    uint32_t r0 = r1;
    uint32_t r4 = a2;
    r0 = ext_081cb184(r0, r1, a2, a3);
    r1 = *(uint32_t *)(uintptr_t)0x08302ac0;
    uint32_t r2 = r0;
    r0 = r4;
    return ext_082fe796(r0, r1, r2, a3);
}
