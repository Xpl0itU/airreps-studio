/*
 * fn_081d9af4 — S705 CM4 image, flash 0x081d9af4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #8]
 *   bl ext_081d923c
 *   ldr r0, [pc, #0]
 *   pop {r3, pc}
 *   .word 0x0424a2b8  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d923c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9af4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = 0x0424a2b8;
    r0 = ext_081d923c(r0, r1, r2, r3);
    r0 = 0x0424a2b8;
    return r0;
}
