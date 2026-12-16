/*
 * fn_082155b0 — S705 CM4 image, flash 0x082155b0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r3, #0
 *   movs r2, #1
 *   bl ext_08302348
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x060788e4  @ pool +0x14
 *   .word 0x0833122c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082155b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060788e4;
    uint32_t r0 = 0x0833122c;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)ext_08302348(r0, r1, 1, 0);
    return 0;
}
