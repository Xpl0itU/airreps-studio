/*
 * fn_0833dd40 — S705 CM4 image, flash 0x0833dd40, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   bl ext_0835e960
 *   movs r3, #0
 *   mov r2, r0
 *   str r3, [sp]
 *   movs r1, #1
 *   mov r0, r4
 *   bl ext_0835e470
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e470(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e960(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dd40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0835e960(a0, a1, a2, a3);
    uint32_t r2 = r0;
    uint32_t r3 = 0;
    uint32_t slot = r3;
    (void)slot;
    return ext_0835e470(r4, 1, r2, r3);
}
