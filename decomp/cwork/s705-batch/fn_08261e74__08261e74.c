/*
 * fn_08261e74 — S705 CM4 image, flash 0x08261e74, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r3, #0x82
 *   movs r2, #1
 *   bl ext_08302348
 *   movs r0, #0x82
 *   pop {r3, pc}
 *   .word 0x060c0e23  @ pool +0x14
 *   .word 0x08331184  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261e74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060c0e23;
    uint32_t r0 = 0x08331184;
    uint32_t r3 = 0x82;
    uint32_t r2 = 1;

    (void)ext_08302348(r0, r1, r2, r3);
    return 0x82;
}
