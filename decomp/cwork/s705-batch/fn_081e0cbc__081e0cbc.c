/*
 * fn_081e0cbc — S705 CM4 image, flash 0x081E0CBC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .word 0x0428fd34  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e0cbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x0428fd34;
    r0 = (r0 != 0) ? 1u : 0u;
    return r0;
}
