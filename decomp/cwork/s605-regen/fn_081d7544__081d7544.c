/*
 * fn_081d7544 — S605 CM4 image, flash 0x081D7544, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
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
 *   bl ext_081d942c
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14209dc0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d942c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d7544(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r2;
    uint32_t r1;
    uint32_t r0;

    r3 = *(uint32_t *)(uintptr_t)0x14209dc0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x44) = a0;
    r3 = 0;
    r2 = a0;
    r1 = r3;
    r0 = 0x20;
    (void)ext_081d942c(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}
