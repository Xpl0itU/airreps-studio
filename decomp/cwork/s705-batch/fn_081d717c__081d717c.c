/*
 * fn_081d717c — S705 CM4 image, flash 0x081d717c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   add r0, sp, #4
 *   bl ext_08301db8
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [sp, #4]
 *   movs r4, #0
 *   strb r4, [r3]
 *   bl ext_08302238
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 *   .word 0x1420a304  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301db8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302238(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d717c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp4 = a1;
    uint32_t r0 = ext_08301db8((uint32_t)(uintptr_t)&sp4, a1, a2, a3);
    uint32_t r3 = 0x1420a304;
    r0 = sp4;
    uint32_t r4 = 0;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r4;
    r0 = ext_08302238(r0, a1, a2, r3);
    r0 = r4;
    return r0;
}
