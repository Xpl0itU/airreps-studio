/*
 * fn_08206e94 — S705 CM4 image, flash 0x08206e94, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_0820c236
 *   .word 0x0606850f  @ pool +0x1c
 *   .word 0x08330a68  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c236(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08206e94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08302348(0x08330a68, 0x0606850f, 1, a0);
    return ext_0820c236(a0, 0x0606850f, 1, a0);
}
