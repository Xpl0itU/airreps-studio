/*
 * fn_081d7544 — S705 CM4 image, flash 0x081d7544, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   str r0, [r3, #0x44]
 *   movs r3, #0
 *   mov r2, r0
 *   mov r1, r3
 *   movs r0, #0x20
 *   bl ext_081d9428
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1420a310  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d7544(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)0x1420a310 + 0x44) = a0;
    uint32_t r0 = ext_081d9428(0x20, 0, a0, 0);
    return 0;
}
