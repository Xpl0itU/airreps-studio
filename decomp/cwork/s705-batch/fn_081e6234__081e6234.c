/*
 * fn_081e6234 — S705 CM4 image, flash 0x081e6234, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08301568
 *   ldr r3, [pc, #4]
 *   str r0, [r3]
 *   pop {r3, pc}
 *   .word 0x142306f4  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301568(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e6234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301568(a0, a1, a2, a3);
    uint32_t r3 = 0x142306f4;
    *(uint32_t *)(uintptr_t)r3 = r0;
    return r0;
}
