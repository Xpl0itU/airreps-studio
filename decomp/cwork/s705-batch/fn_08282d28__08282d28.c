/*
 * fn_08282d28 — S705 CM4 image, flash 0x08282d28, 26 bytes.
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
 *   bl ext_081fc2f0
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_0827611a
 *   .word 0x06039a8c  @ pool +0x1c
 *   .word 0x08307943  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827611a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08282d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = a0;
    uint32_t r1 = 0x06039a8c;
    uint32_t r0 = 0x08307943;
    uint32_t r2 = 1;
    (void)ext_081fc2f0(r0, r1, r2, r3);
    r0 = r4;
    return ext_0827611a(r0, r1, r2, r3);
}
