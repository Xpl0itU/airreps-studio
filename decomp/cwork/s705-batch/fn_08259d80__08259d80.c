/*
 * fn_08259d80 — S705 CM4 image, flash 0x08259d80, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   movs r2, #2
 *   strb r2, [r3]
 *   bl ext_08259a6c
 *   pop.w {r3, lr}
 *   mov.w r0, #0x3e8
 *   b.w ext_08259a94
 *   .word 0x1423ae2d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08259a6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259a94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08259d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)0x1423ae2d = 2;
    (void)ext_08259a6c(a0, a1, 2, 0x1423ae2d);
    return ext_08259a94(0x3e8, a1, 2, a3);
}
