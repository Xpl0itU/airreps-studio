/*
 * fn_0821e950 — S705 CM4 image, flash 0x0821e950, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08302348
 *   mov r1, r4
 *   movs r0, #0
 *   bl ext_0821e618
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14233dd4  @ pool +0x1c
 *   .word 0x06081ebd  @ pool +0x20
 *   .word 0x08330a30  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e618(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821e950(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14233dd4;
    uint32_t r1 = 0x06081ebd;
    uint32_t r0 = 0x08330a30;
    uint32_t r2 = 0;
    (void)ext_08302348(r0, r1, r2, a3);
    r1 = r4;
    r0 = 0;
    (void)ext_0821e618(r0, r1, r2, a3);
    return r4;
}
