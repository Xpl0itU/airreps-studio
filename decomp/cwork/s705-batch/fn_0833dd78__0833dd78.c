/*
 * fn_0833dd78 — S705 CM4 image, flash 0x0833dd78, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   str r3, [sp, #4]
 *   str r4, [sp]
 *   mov r3, r2
 *   mov r2, r1
 *   mov r1, r4
 *   bl ext_0835e1c0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e1c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dd78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0835e1c0(a0, 0, a1, a2);
}
