/*
 * fn_081d717c — S605 CM4 image, flash 0x081D717C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   add r0, sp, #4
 *   bl ext_08306158
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [sp, #4]
 *   movs r4, #0
 *   strb r4, [r3]
 *   bl ext_083052c8
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x14209db4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083052c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306158(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d717c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stk[2];
    uint32_t r0;
    uint32_t r3;
    uint32_t r4 = 0;

    stk[0] = a1;
    stk[1] = a0;
    (void)ext_08306158((uint32_t)(uintptr_t)((uint8_t *)stk + 4), a1, a2, a3);
    r3 = *(uint32_t *)(uintptr_t)0x14209db4;
    r0 = stk[1];
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    (void)ext_083052c8(r0, a1, a2, r3);
    r0 = r4;
    return r0;
}
