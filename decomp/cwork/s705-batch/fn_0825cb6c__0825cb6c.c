/*
 * fn_0825cb6c — S705 CM4 image, flash 0x0825cb6c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   strh r1, [r3]
 *   movs r2, #1
 *   mov r3, r1
 *   ldr r1, [pc, #0x10]
 *   bl ext_08302348
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x142085a0  @ pool +0x18
 *   .word 0x08330db0  @ pool +0x1c
 *   .word 0x060bc5aa  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825cb6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint16_t *)(uintptr_t)0x142085a0 = (uint16_t)a1;
    uint32_t r3 = a1;
    (void)ext_08302348(0x08330db0, 0x060bc5aa, 1, r3);
    return 0;
}
