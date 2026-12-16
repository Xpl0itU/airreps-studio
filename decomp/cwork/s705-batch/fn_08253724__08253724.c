/*
 * fn_08253724 — S705 CM4 image, flash 0x08253724, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r3, lr}
 * ldr r1, [pc, #0x18]
 * ldr r0, [pc, #0x18]
 * movs r2, #0
 * bl ext_08302348
 * movs r2, #0
 * mov r0, r2
 * movs r1, #5
 * bl ext_082527c0
 * movs r0, #0
 * pop {r3, pc}
 * .word 0x060b25b6  @ pool +0x1c
 * .word 0x08330d40  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082527c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060b25b6;
    uint32_t r0 = 0x08330d40;
    uint32_t r2 = 0;
    (void)ext_08302348(r0, r1, r2, a3);
    r2 = 0;
    r0 = r2;
    r1 = 5;
    (void)ext_082527c0(r0, r1, r2, a3);
    return 0;
}
