/*
 * fn_081fd14c — S705 CM4 image, flash 0x081fd14c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   ldr r0, [pc, #0x18]
 *   mov r4, r1
 *   bl ext_081fbf8c
 *   bl ext_081fbf98
 *   mov r1, r5
 *   mov r2, r0
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_081fbfa8
 *   .word 0x081fd0b5  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fbf8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fbf98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fbfa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd14c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_081fbf8c(0x081fd0b5, a1, a2, a3);
    r0 = ext_081fbf98(r0, a1, a2, a3);
    return ext_081fbfa8(r4, a0, r0, a3);
}
