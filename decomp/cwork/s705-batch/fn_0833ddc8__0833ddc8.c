/*
 * fn_0833ddc8 — S705 CM4 image, flash 0x0833ddc8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   ldr r0, [pc, #4]
 *   bl ext_0835e260
 *   pop {r3, pc}
 *   .word 0x01020001  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833ddc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0835e260(0x01020001, a0, a2, a3);
}
