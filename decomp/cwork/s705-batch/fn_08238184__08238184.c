/*
 * fn_08238184 — S705 CM4 image, flash 0x08238184, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r0, r3
 *   mov r4, r2
 *   ldr r2, [r2]
 *   bl ext_08301508
 *   ldr r3, [sp, #8]
 *   ldr r2, [r4]
 *   str r2, [r3]
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08238184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    uint32_t stack_sp[4] = {0};
    r0 = r3;
    r4 = r2;
    r2 = *(uint32_t *)(uintptr_t)r2;
    r0 = ext_08301508(r0, r1, r2, r3);
    r3 = *(uint32_t *)((uint8_t *)stack_sp + 8);
    r2 = *(uint32_t *)(uintptr_t)r4;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return 0u;
}
