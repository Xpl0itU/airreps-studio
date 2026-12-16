/*
 * fn_0823c980 — S705 CM4 image, flash 0x0823c980, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0xc]
 *   mov r4, r0
 *   movs r2, #0xb8
 *   bl ext_08301508
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423a0d8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823c980(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = 0x1423a0d8;
    uint32_t r2 = 0xb8;
    uint32_t r4 = r0;
    r0 = ext_08301508(r0, r1, r2, a3);
    r0 = r4;
    return r0;
}
