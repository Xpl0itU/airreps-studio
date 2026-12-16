/*
 * fn_08240894 — S705 CM4 image, flash 0x08240894, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08240848
 *   ldr r3, [pc, #8]
 *   str r0, [r3]
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423a7b0  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08240848(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240894(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08240848(a0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0x1423a7b0u = r0;
    return 0;
}
