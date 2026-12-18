/*
 * fn_082f9a2a — S705 CM4 image, flash 0x082F9A2A, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   mov r0, sp
 *   bl ext_082f402c
 *   ldr r3, [sp]
 *   str r3, [r4]
 *   ldr r3, [sp, #4]
 *   str r3, [r4, #4]
 *   movs r0, #0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f402c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9a2a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t stack[2] = {a0, a1};
    (void)ext_082f402c((uint32_t)(uintptr_t)stack, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = stack[0];
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = stack[1];
    return 0;
}
