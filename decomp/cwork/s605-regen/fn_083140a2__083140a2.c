/*
 * fn_083140a2 — S605 CM4 image, flash 0x083140A2, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   lsrs r0, r0, #8
 *   adr r0, #0
 *   cmp r3, #0xff
 *   ldr r4, [pc, #0]
 *   strb r7, [r7, r3]
 *   b.w ext_08112cb4
 *   .word 0x9fff09fe
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08112cb4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083140a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r7 = 0;

    a0 = a0 >> 8;
    a0 = (uint32_t)(uintptr_t)0x083140a8u;
    (void)(a3 == 0xffu);
    r4 = *(uint32_t *)(uintptr_t)0x083140acu;
    *(uint8_t *)((uintptr_t)r7 + a3) = (uint8_t)r7;
    return ext_08112cb4(a0, a1, a2, a3);
}
