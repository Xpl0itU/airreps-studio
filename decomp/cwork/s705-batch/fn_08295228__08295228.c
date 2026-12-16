/*
 * fn_08295228 — S705 CM4 image, flash 0x08295228, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fd196
 *   ldr r3, [pc, #8]
 *   str.w r0, [r3, #0x670]
 *   pop {r3, pc}
 *   .word 0xb0010000  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd196(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295228(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fd196(a0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0xb0010670u = r0;
    return r0;
}
