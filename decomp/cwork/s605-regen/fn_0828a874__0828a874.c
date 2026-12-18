/*
 * fn_0828a874 — S605 CM4 image, flash 0x0828A874, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   strb.w r3, [sp, #4]
 *   ldr r3, [r4, #0x28]
 *   add r2, sp, #4
 *   movs r1, #0xa
 *   mov r0, r4
 *   blx r3
 *   b ext_0828a808
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828a808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828a874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t sp = 0;
    a3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)sp + 4) = (uint8_t)a3;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    a2 = sp + 4;
    a1 = 0xa;
    a0 = r4;
    ext_0828a808(a0, a1, a2, a3);
    return ext_0828a808(a0, a1, a2, a3);
}
